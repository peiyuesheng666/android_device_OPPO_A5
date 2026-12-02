#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Read-only PBAM00 C17 boot/vendor flash gate; never creates an image variant.

Requires Linux root for read-only local loop mounts. Outputs must be a new
directory on a disk with space for one expanded vendor image and one APEX
payload. No device access, image mutation, source staging changes or flashing.
Packaged APEX contracts are checked; actual apexd activation still needs runtime
verification. A passed result is a static gate, never hardware acceptance.
"""
import argparse
from contextlib import contextmanager
import datetime
import gzip
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import re
import shutil
import stat
import struct
import subprocess
import sys
import tempfile
import traceback
import xml.etree.ElementTree as ET
import zipfile


GIB = 1024 ** 3


def sha(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for chunk in iter(lambda: stream.read(8 * 1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def require(condition, message):
    if not condition:
        raise ValueError(message)


def load_module(path, name):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def kernel_banner_release(image):
    # hci_sock.c also embeds "Linux version %s (%s)". Only the complete,
    # NUL-delimited numeric linux_banner is evidence of the built kernel.
    banners = re.findall(
        rb'(?:\A|(?<=\x00))Linux version ([0-9]+\.[0-9]+\.[0-9]+[-+._A-Za-z0-9]*)'
        rb'[ \t]+\([^\x00\n]+\)[^\x00\n]*\n\x00', image)
    require(len(banners) == 1, 'Cannot identify unique real kernel release in boot Image')
    return banners[0].decode('ascii')


def validate_policy_version(version):
    # Android's BOARD_API_LEVEL-based policy uses YYYYMM; older mappings use
    # major.minor. This validates syntax only: exact mapping files and strict
    # secilc compilation below remain mandatory for either representation.
    require(re.fullmatch(r'(?:[0-9]+\.[0-9]+|[1-9][0-9]{3}(?:0[1-9]|1[0-2]))', version)
            is not None, 'Unexpected vendor policy version')
    return version


class Gate:
    def __init__(self, args):
        self.a = args
        self.root = args.output.resolve()
        for directory in (args.c17_system, args.host_bin, Path(__file__).resolve().parent):
            require(not self.root.is_relative_to(directory), 'Output must be outside source/staging/tool directories')
        self.root.mkdir(parents=True, exist_ok=False)
        self.commands = []
        self.inputs = {}
        self.errors = []
        self.steps = {}
        self.sequence = 0
        self.env = dict(os.environ, TMPDIR=str(self.root))
        self.mounts = []

    def remember(self, path):
        path = path.resolve(strict=True)
        require(path.is_file(), 'Not a regular input file: ' + str(path))
        record = {'bytes': path.stat().st_size, 'sha256': sha(path)}
        previous = self.inputs.setdefault(str(path), record)
        require(previous == record, 'Input changed during preflight: ' + str(path))
        return record

    def run(self, name, command, check=True):
        self.sequence += 1
        stem = f'{self.sequence:04d}-{name}'
        command = list(map(str, command))
        record = {'name': name, 'argv': command}
        self.commands.append(record)
        try:
            result = subprocess.run(command, stdout=subprocess.PIPE,
                                    stderr=subprocess.PIPE, env=self.env)
        except OSError as exc:
            record['launch_error'] = str(exc)
            (self.root / (stem + '.stderr')).write_text(traceback.format_exc())
            raise
        (self.root / (stem + '.stdout')).write_bytes(result.stdout)
        (self.root / (stem + '.stderr')).write_bytes(result.stderr)
        record.update(exit=result.returncode, stdout=stem + '.stdout',
                      stderr=stem + '.stderr',
                      stdout_bytes=len(result.stdout), stderr_bytes=len(result.stderr),
                      stdout_sha256=hashlib.sha256(result.stdout).hexdigest(),
                      stderr_sha256=hashlib.sha256(result.stderr).hexdigest())
        if check and result.returncode:
            raise RuntimeError(f'{name} exited {result.returncode}; see {stem}.stdout/.stderr')
        return result

    def tool(self, name, host=False):
        path = self.a.host_bin / name if host else Path(shutil.which(name) or '')
        require(path.is_file() and os.access(path, os.X_OK), 'Required executable missing: ' + str(path or name))
        self.remember(path)
        return str(path)

    def step(self, name, function):
        try:
            value = function()
            self.steps[name] = {'passed': True, 'details': value}
            return value
        except Exception as exc:
            self.errors.append(name + ': ' + str(exc))
            self.steps[name] = {'passed': False, 'error': str(exc)}
            (self.root / (name + '.exception.txt')).write_text(traceback.format_exc())
            return None

    def snapshot_file(self, source, destination):
        source = Path(source)
        require(source.is_file(), 'Required input missing: ' + str(source))
        record = self.remember(source)
        destination.parent.mkdir(parents=True, exist_ok=True)
        with source.open('rb') as inp, destination.open('xb') as out:
            shutil.copyfileobj(inp, out, 8 * 1024 * 1024)
        require(sha(destination) == record['sha256'], 'Snapshot differs: ' + str(source))

    def snapshot_contracts(self, source, destination):
        destination.mkdir(parents=True, exist_ok=True)
        for directory in ('etc/vintf', 'etc/selinux'):
            tree = source / directory
            for path in sorted(tree.rglob('*')) if tree.exists() else []:
                if path.is_file():
                    require(path.resolve().is_relative_to(source.resolve()), 'Contract symlink escapes partition: ' + str(path))
                    self.snapshot_file(path, destination / path.relative_to(source))
        for name in ('build.prop', 'etc/build.prop'):
            if (source / name).is_file():
                self.snapshot_file(source / name, destination / name)

    def mount(self, image, point, ext4=False):
        point.mkdir(parents=True, exist_ok=False)
        options = 'loop,ro,noload' if ext4 else 'loop,ro'
        self.run('mount-readonly', [self.mount_tool, '-o', options, image, point])
        self.mounts.append(point)

    def unmount(self, point):
        self.run('unmount', [self.umount_tool, point])
        self.mounts.remove(point)

    @contextmanager
    def scratch(self, prefix):
        directory = Path(tempfile.mkdtemp(prefix=prefix, dir=self.root))
        try:
            yield directory
        finally:
            # Never delete a live mount or its backing file after umount fails.
            if not any(point.is_relative_to(directory) for point in self.mounts):
                shutil.rmtree(directory)

    def prerequisites(self):
        require(sys.platform.startswith('linux') and os.geteuid() == 0,
                'Linux root is required for local read-only mounts; no device commands are used')
        self.remember(Path(__file__))
        for path in (self.a.boot, self.a.vendor):
            require(not path.resolve().is_relative_to(self.root), 'Input must be outside new output directory')
            self.remember(path)
        self.mount_tool, self.umount_tool = self.tool('mount'), self.tool('umount')
        self.host = {name: self.tool(name, host=True) for name in
                     ('simg2img', 'secilc', 'checkvintf', 'deapexer', 'debugfs_static', 'fsck.erofs')}
        require(shutil.disk_usage(self.root).free >= 3 * GIB,
                'Need at least 3 GiB on output disk for local image/APEX scratch')
        for part in ('system', 'system_ext', 'product'):
            require((self.a.c17_system / part).is_dir(), 'C17 partition staging missing: ' + part)
        return {'tools': self.host, 'scratch_disk': str(self.root), 'device_commands': False}

    def boot(self):
        data = self.a.boot.read_bytes()
        require(data[:8] == b'ANDROID!' and 1632 <= len(data) <= 67108864,
                'Expected PBAM00 boot image within actual 64 MiB partition')
        ks, ka, rs, ra, ss, sa, ta, page, version, osbits = struct.unpack_from('<10I', data, 8)
        require((ka, ra, ta, page, version, ss) ==
                (0x80008000, 0x81000000, 0x80000100, 2048, 0, 0), 'Unexpected PBAM00 boot geometry')
        start = page + ((ks + page - 1) // page) * page
        require(ks > 0 and rs > 0 and start + rs <= len(data), 'Truncated boot components')
        kernel = data[page:page + ks]
        tools = Path(__file__).resolve().parent
        helper = tools / 'verify-kernel-runtime-links.py'
        self.remember(helper)
        module = load_module(helper, 'pbam00_kernel_runtime_links')
        baseline = tools.parent / 'src/compat/a5-original-sound-cpu-bindings.json'
        self.remember(baseline)
        image, trees = module.inspect_kernel(kernel)
        chosen = [(blob, tree) for blob, tree in trees
                  if tree.get('/::qcom,board-id') == struct.pack('>3I', 11, 1, 18031)]
        require(len(chosen) == 1, 'Expected exactly one actual PBAM00 DTB')
        dtb, tree = chosen[0]
        checks = module.verify_tree(tree)
        release = kernel_banner_release(image)
        require(release == '4.19.325-peiyuesheng-OPPOA5-kernel', 'Unexpected real kernel release: ' + release)
        require(image.count(b'IKCFG_ST') == image.count(b'IKCFG_ED') == 1, 'Unique embedded IKCONFIG missing')
        cfg = gzip.decompress(image.split(b'IKCFG_ST', 1)[1].split(b'IKCFG_ED', 1)[0])
        lines = cfg.decode().splitlines()
        for option in ('CONFIG_EXT4_FS=y', 'CONFIG_EROFS_FS=y', 'CONFIG_F2FS_FS=y',
                       'CONFIG_IKCONFIG=y', 'CONFIG_IKCONFIG_PROC=y'):
            require(option in lines, 'Required real kernel config missing: ' + option)
        self.kernel_release = self.root / 'kernel.release'
        self.kernel_config = self.root / 'kernel.config'
        self.kernel_release.write_text(release + '\n')
        self.kernel_config.write_bytes(cfg)
        cmdline = (data[64:576].split(b'\0', 1)[0] + b' ' + data[608:1632].split(b'\0', 1)[0]).decode().strip()
        options = cmdline.split()
        require(not any('selinux=permissive' in word for word in options), 'Formal boot must remain strict before Permissiver')
        for option in ('a5logpart=1', 'ramoops.console_size=0x20000', 'ramoops.pmsg_size=0x20000',
                       'ramoops.mem_size=0x100000', 'ramoops.record_size=0x20000', 'ramoops.dump_oops=1'):
            require(option in options, 'Persistent log boot argument missing: ' + option)
        ramoops = module.verify_ramoops_boot(tree, options, lines)
        boot_helper = tools / 'verify-formal-boot.py'
        self.remember(boot_helper)
        parser = load_module(boot_helper, 'pbam00_formal_boot')
        ramdisk = data[start:start + rs]
        entry_owners = {}
        entries = parser.cpio_entries(gzip.decompress(ramdisk) if ramdisk.startswith(b'\x1f\x8b') else ramdisk,
                                      entry_owners=entry_owners)
        mode, init = entries['init']
        require(entry_owners['init'] == (0, 0), 'Root init must be owned by root:root')
        require(stat.S_ISREG(mode) and mode & 0o111 and init.startswith(b'\x7fELF'), 'Missing executable real ramdisk init')
        require(stat.S_IMODE(mode) == 0o750, 'Root init differs from proven 0750 layout')
        require('system/init' not in entries, 'Obsolete misplaced /system/init remains in ramdisk')
        require(b'PBAM00_METADATA ready backend=/cache/metadata before=selinux_setup' in init,
                'Required formal metadata init implementation missing')
        fstab = entries['fstab.qcom'][1].decode()
        rows = [line.split() for line in fstab.splitlines() if line.strip() and not line.lstrip().startswith('#')]
        require([r[2] for r in rows if r[1] == '/system'] == ['ext4', 'erofs'], 'Missing real dual-format system fstab')
        require(any(r[1] == '/cache' and r[2] == 'ext4' and 'first_stage_mount' in r[4].split(',') for r in rows),
                'Metadata backend cache is not a first-stage mount')
        (self.root / 'boot-fstab.qcom').write_text(fstab)
        return {'kernel_sha256': hashlib.sha256(kernel).hexdigest(), 'Image_sha256': hashlib.sha256(image).hexdigest(),
                'DTB_sha256': hashlib.sha256(dtb).hexdigest(), 'DTB_count': len(trees),
                'release': release, 'embedded_config_sha256': hashlib.sha256(cfg).hexdigest(),
                'runtime_link_checks': checks, 'cmdline': cmdline, 'ramoops': ramoops,
                'init_sha256': hashlib.sha256(init).hexdigest(), 'init_build_id': parser.elf_build_id(init),
                'init_mode': oct(mode), 'init_uid': entry_owners['init'][0],
                'init_gid': entry_owners['init'][1], 'misplaced_system_init_absent': True}

    def apexes(self, partition, source):
        directory = source / 'apex'
        if not directory.exists():
            return
        capex = sorted(directory.rglob('*.capex'))
        require(not capex, 'Compressed APEX unsupported; refusing incomplete gate: ' + ', '.join(map(str, capex)))
        for package in sorted(directory.rglob('*.apex')):
            original = self.remember(package)
            info = self.run('apex-info', [self.host['deapexer'], '--debugfs_path', self.host['debugfs_static'],
                            '--fsckerofs_path', self.host['fsck.erofs'], 'info', package])
            manifest = json.loads(info.stdout)
            name = manifest['name']
            require(re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_.-]*', name) is not None, 'Unsafe APEX module name')
            require(name not in self.apex_names, 'Duplicate packaged APEX module requires actual activation resolution: ' + name)
            self.apex_names.add(name)
            require('version' in manifest, 'APEX manifest version missing')
            destination = self.maps['/apex'] / name
            fragments = []
            with self.scratch('apex-') as temp:
                payload = temp / 'apex_payload.img'
                with zipfile.ZipFile(package) as archive:
                    require('apex_payload.img' in archive.namelist(), 'APEX payload missing')
                    require(len(archive.namelist()) == len(set(archive.namelist())), 'Duplicate APEX ZIP entry')
                    with archive.open('apex_payload.img') as inp, payload.open('xb') as out:
                        shutil.copyfileobj(inp, out, 8 * 1024 * 1024)
                payload_hash = sha(payload)
                point = temp / 'mounted'
                self.mount(payload, point)
                try:
                    tree = point / 'etc/vintf'
                    for path in sorted(tree.rglob('*')) if tree.exists() else []:
                        if path.is_file():
                            require(path.resolve().is_relative_to(point.resolve()), 'APEX fragment escapes payload')
                            target = destination / path.relative_to(point)
                            target.parent.mkdir(parents=True, exist_ok=True)
                            content = path.read_bytes()
                            target.write_bytes(content)
                            ET.fromstring(content)
                            fragments.append({'path': str(path.relative_to(point)), 'bytes': len(content),
                                              'sha256': hashlib.sha256(content).hexdigest()})
                    (destination / 'etc/vintf').mkdir(parents=True, exist_ok=True)
                finally:
                    self.unmount(point)
            require(sha(package) == original['sha256'], 'APEX package changed during extraction')
            ET.SubElement(self.apex_infos, 'apex-info', {'moduleName': name, 'modulePath': str(package),
                'preinstalledModulePath': str(package), 'versionCode': str(manifest['version']),
                'versionName': manifest.get('versionName', ''), 'isFactory': 'true', 'isActive': 'true',
                'lastUpdateMillis': '0', 'provideSharedApexLibs': 'false', 'partition': partition.upper()})
            self.apex_records.append({'source': str(package), 'partition': partition, 'manifest': manifest,
                                      'package': original, 'payload_sha256': payload_hash, 'fragments': fragments})
            (self.root / 'apex-packages.json').write_text(json.dumps(self.apex_records, indent=2) + '\n')

    def contracts(self):
        self.maps = {name: self.root / 'contracts' / name.lstrip('/') for name in
                     ('/system', '/system_ext', '/product', '/vendor', '/odm', '/apex')}
        self.apex_names, self.apex_records = set(), []
        self.apex_infos = ET.Element('apex-info-list')
        for name, path in self.maps.items():
            path.mkdir(parents=True, exist_ok=True)
        for part in ('system', 'system_ext', 'product'):
            source = self.a.c17_system / part
            self.snapshot_contracts(source, self.maps['/' + part])
            self.apexes(part, source)
        with self.a.vendor.open('rb') as stream:
            header = stream.read(28)
        sparse = len(header) >= 28 and struct.unpack_from('<I', header)[0] == 0xed26ff3a
        expanded = struct.unpack_from('<I', header, 12)[0] * struct.unpack_from('<I', header, 16)[0] if sparse else self.a.vendor.stat().st_size
        require(0 < expanded <= 1476395008, 'Vendor exceeds real PBAM00 partition')
        with self.scratch('vendor-') as temp:
            raw = self.a.vendor
            if sparse:
                raw = temp / 'vendor.raw.img'
                self.run('expand-local-vendor', [self.host['simg2img'], self.a.vendor, raw])
            require(raw.stat().st_size == expanded, 'Vendor expanded length differs from header')
            point = temp / 'mounted'
            self.mount(raw, point, ext4=True)
            try:
                self.snapshot_contracts(point, self.maps['/vendor'])
                odm = point / 'odm'
                require(odm.is_dir() and odm.resolve().is_relative_to(point.resolve()), 'Expected real vendor/odm directory')
                self.snapshot_contracts(odm, self.maps['/odm'])
                self.apexes('vendor', point)
                self.apexes('odm', odm)
            finally:
                self.unmount(point)
        require(self.apex_records, 'No preinstalled APEX found; refusing incomplete platform contract')
        ET.ElementTree(self.apex_infos).write(self.maps['/apex'] / 'apex-info-list.xml', encoding='utf-8', xml_declaration=True)
        props = {}
        for part in ('/vendor', '/odm'):
            for name in ('build.prop', 'etc/build.prop'):
                path = self.maps[part] / name
                if path.is_file():
                    for line in path.read_text().splitlines():
                        if line.strip() and not line.lstrip().startswith('#') and '=' in line:
                            key, value = line.split('=', 1)
                            require(key not in props or props[key] == value, 'Conflicting vendor/odm property: ' + key)
                            props[key] = value
        require(props.get('ro.product.first_api_level') == '27', 'Actual vendor shipping API must remain 27')
        self.props = props
        return {'vendor_sparse': sparse, 'vendor_expanded_bytes': expanded,
                'shipping_api': props['ro.product.first_api_level'], 'APEX_count': len(self.apex_records),
                'APEX_state': 'preinstalled package contracts; runtime activation not verified',
                'dirmaps': {name: str(path) for name, path in self.maps.items()}}

    def policy(self):
        vendor = self.maps['/vendor'] / 'etc/selinux'
        version = (vendor / 'plat_sepolicy_vers.txt').read_text().strip()
        genfs = (vendor / 'genfs_labels_version.txt').read_text().strip()
        validate_policy_version(version)
        require(genfs.isdecimal(), 'Unexpected genfs label version')
        files = []
        for part, filename in (('/system', 'plat'), ('/system_ext', 'system_ext'), ('/product', 'product')):
            directory = self.maps[part] / 'etc/selinux'
            files.extend([directory / (filename + '_sepolicy.cil'), directory / 'mapping' / (version + '.cil')])
        files += [vendor / 'plat_pub_versioned.cil', vendor / 'vendor_sepolicy.cil']
        genfs_path = self.maps['/system'] / 'etc/selinux' / ('plat_sepolicy_genfs_' + genfs + '.cil')
        files.append(genfs_path)
        odm = self.maps['/odm'] / 'etc/selinux/odm_sepolicy.cil'
        if odm.is_file():
            files.append(odm)
        for path in files:
            require(path.is_file() and path.stat().st_size, 'Required policy input missing: ' + str(path))
        result = self.run('strict-c17-secilc', [self.host['secilc'], '-m', '-M', 'true', '-G', '-c', '31',
                         *files, '-o', self.root / 'c17-policy-check.bin', '-f', self.root / 'c17-policy-check.contexts'], check=False)
        record = {'exit': result.returncode, 'neverallow_checks_enabled': True,
                  'inputs': {str(path): sha(path) for path in files}}
        (self.root / 'policy.json').write_text(json.dumps(record, indent=2) + '\n')
        require(result.returncode == 0, 'Strict C17 policy compilation failed; see raw secilc logs')
        return record

    def vintf(self):
        command = [self.host['checkvintf'], '--check-compat']
        for name, directory in self.maps.items():
            command.extend(['--dirmap', name + ':' + str(directory)])
        # Use actual unmodified vendor properties; never raise shipping API,
        # rewrite FCM, suppress HALs or change the real kernel release.
        properties = {'ro.product.first_api_level': '27', 'apex.all.ready': 'true'}
        for key in ('ro.boot.product.hardware.sku', 'ro.boot.product.vendor.sku',
                    'ro.vendor.build.version.sdk', 'ro.board.api_level', 'ro.board.first_api_level'):
            if key in self.props:
                properties[key] = self.props[key]
        for key, value in properties.items():
            command.extend(['--property', key + '=' + value])
        command.extend(['--kernel', str(self.kernel_release) + ':' + str(self.kernel_config)])
        result = self.run('c17-checkvintf', command, check=False)
        record = {'exit': result.returncode, 'properties': properties,
                  'kernel_release_source': 'actual boot kernel Image Linux version string',
                  'kernel_config_source': 'actual boot kernel embedded IKCONFIG',
                  'apex_all_ready': 'host contract enumeration only, not claimed device runtime state'}
        (self.root / 'vintf.json').write_text(json.dumps(record, indent=2) + '\n')
        require(result.returncode == 0, 'C17 VINTF compatibility failed; see raw checkvintf logs')
        return record

    def finish(self):
        # A failed unmount must never be hidden by cleanup; leave its source and
        # mount evidence in the output directory rather than deleting backing data.
        for point in list(reversed(self.mounts)):
            try:
                self.unmount(point)
            except Exception as exc:
                self.errors.append('Cleanup unmount failed: ' + str(exc))
        changed = []
        for path, original in self.inputs.items():
            try:
                if not Path(path).is_file() or sha(Path(path)) != original['sha256']:
                    changed.append(path)
            except OSError:
                changed.append(path)
        # Mounted-file inputs disappear after unmount; their bytes were snapshotted
        # and checked, and the containing vendor image is rehashed separately.
        changed = [path for path in changed if not Path(path).is_relative_to(self.root)]
        if changed:
            self.errors.append('Original inputs changed: ' + ', '.join(changed))
        passed = not self.errors and all(self.steps.get(name, {}).get('passed') for name in
                                        ('prerequisites', 'boot', 'contracts', 'policy', 'vintf'))
        record = {'time': datetime.datetime.now().astimezone().isoformat(),
                  'status': 'C17_STATIC_PREFLIGHT_PASSED' if passed else 'C17_PREFLIGHT_FAILED_DO_NOT_FLASH',
                  'device': 'PBAM00', 'serial': 'b658f72c', 'static_flash_gate_passed': bool(passed),
                  'runtime_verified': False, 'device_operations': False, 'image_mutations': False,
                  'Permissiver_applied': False, 'original_inputs_unchanged': not changed,
                  'errors': self.errors, 'steps': self.steps, 'commands': self.commands,
                  'inputs': self.inputs, 'mounted_paths_remaining': list(map(str, self.mounts)),
                  'limits': ['Failure prohibits C17 boot flashing', 'Pass covers static local compatibility only',
                             'Verify target identity and exact image hashes immediately before each write',
                             'Actual C17 and PixelOS boot/use require separate acceptance',
                             'Actual APEX activation, metadata relabel and AConfig require runtime observation',
                             'Official build provenance remains package-rom/formal-boot checks responsibility',
                             'Record subsequent Permissiver deployment separately from formal images']}
        (self.root / 'report.json').write_text(json.dumps(record, indent=2, ensure_ascii=False) + '\n')
        print(record['status'])
        print('Report:', self.root / 'report.json')
        return 0 if passed else 1


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--boot', type=Path, required=True, help='Exact unchanged formal boot.img')
    parser.add_argument('--vendor', type=Path, required=True, help='Matching unchanged formal ext4 vendor.img (sparse or raw)')
    parser.add_argument('--c17-system', type=Path, required=True, help='Actual C17 staging containing system, system_ext, product')
    parser.add_argument('--host-bin', type=Path, required=True, help='Built Android host linux-x86/bin directory')
    parser.add_argument('--output', type=Path, required=True, help='New report/scratch directory; never reused')
    args = parser.parse_args()
    for field in ('boot', 'vendor', 'c17_system', 'host_bin'):
        # Missing inputs are reported by prerequisites in report.json too.
        setattr(args, field, getattr(args, field).resolve())
    gate = Gate(args)
    try:
        if gate.step('prerequisites', gate.prerequisites) is not None:
            boot = gate.step('boot', gate.boot)
            contracts = gate.step('contracts', gate.contracts)
            if contracts is not None:
                gate.step('policy', gate.policy)
                if boot is not None:
                    gate.step('vintf', gate.vintf)
    except BaseException:
        gate.errors.append('Interrupted or unexpected exception; preflight incomplete')
        (gate.root / 'fatal.exception.txt').write_text(traceback.format_exc())
    return gate.finish()


if __name__ == '__main__':
    raise SystemExit(main())
