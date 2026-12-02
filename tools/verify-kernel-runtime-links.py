#!/usr/bin/env python3
"""Check compiled PBAM00 DTB links required by the real 4.19 drivers."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import zlib


def cells(value):
    if len(value) % 4:
        raise ValueError('Unaligned DTB cells')
    return list(struct.unpack('>' + str(len(value) // 4) + 'I', value))


def parse_fdt(blob):
    header = struct.unpack_from('>10I', blob)
    if header[0] != 0xd00dfeed or header[1] != len(blob):
        raise ValueError('Invalid FDT header')
    pos, end, strings = header[2], header[2] + header[9], header[3]
    stack, result = [], {}
    while pos < end:
        token = struct.unpack_from('>I', blob, pos)[0]
        pos += 4
        if token == 1:
            stop = blob.index(0, pos)
            stack.append(blob[pos:stop].decode())
            pos = (stop + 4) & ~3
        elif token == 2:
            stack.pop()
        elif token == 3:
            size, name = struct.unpack_from('>2I', blob, pos)
            pos += 8
            stop = blob.index(0, strings + name)
            key = blob[strings + name:stop].decode()
            result[('/'.join(stack) or '/') + '::' + key] = blob[pos:pos + size]
            pos = (pos + size + 3) & ~3
        elif token == 4:
            continue
        elif token == 9:
            return result
        else:
            raise ValueError('Invalid FDT structure token')
    raise ValueError('FDT end token absent')


def inspect_kernel(blob):
    decoder = zlib.decompressobj(31)
    image = decoder.decompress(blob)
    if not decoder.eof or image[56:60] != b'ARM\x64':
        raise ValueError('Expected a complete gzip ARM64 Image')
    tail, trees = decoder.unused_data, []
    offset = 0
    while offset < len(tail):
        if not tail[offset:].strip(b'\0'):
            break
        magic, size = struct.unpack_from('>II', tail, offset)
        if magic != 0xd00dfeed or size < 40 or offset + size > len(tail):
            raise ValueError('Invalid appended FDT boundary')
        data = tail[offset:offset + size]
        trees.append((data, parse_fdt(data)))
        offset += size
    return image, trees


def ramoops_layout(nr_cpu_ids):
    """Mirror ram.c allocation, including even-sized dump/ftrace zones."""
    if nr_cpu_ids not in range(1, 9):
        raise ValueError('A5 nr_cpu_ids must be between 1 and CONFIG_NR_CPUS=8')
    dump_bytes = 0x100000 - 0x20000 - 0x1000 - 0x20000
    count = dump_bytes // 0x20000
    dump_size = (dump_bytes // count) & ~1
    position = count * dump_size
    console_start = position
    position += 0x20000
    ftrace_start = position
    ftrace_size = (0x1000 // nr_cpu_ids) & ~1
    position += nr_cpu_ids * ftrace_size
    pmsg_start = position
    position += 0x20000
    return {'nr_cpu_ids': nr_cpu_ids, 'dump_count': count, 'dump_zone_bytes': dump_size,
            'console_start': console_start, 'console_bytes': 0x20000,
            'ftrace_start': ftrace_start, 'ftrace_count': nr_cpu_ids,
            'ftrace_zone_bytes': ftrace_size, 'pmsg_start': pmsg_start,
            'pmsg_bytes': 0x20000, 'allocated_end': position,
            'unallocated_tail_bytes': 0x100000 - position}


def verify_ramoops_tree(tree):
    checks = []
    def require(name, condition):
        if not condition:
            raise ValueError(name)
        checks.append(name)
    nodes = [key.rsplit('::', 1)[0] for key, value in tree.items()
             if key.endswith('::compatible') and b'ramoops' in value.rstrip(b'\0').split(b'\0')]
    require('Exactly one A5 ramoops node', nodes == ['/reserved-memory/ramoops@0x91400000'])
    node = nodes[0]
    for path in ('/', '/reserved-memory'):
        for key in ('#address-cells', '#size-cells'):
            raw = tree.get(path + '::' + key)
            require('Ramoops parent cell encoding ' + path + ' ' + key,
                    raw == struct.pack('>I', 2))
        require('Enabled ramoops parent ' + path,
                tree.get(path + '::status') in (None, b'okay\0', b'ok\0'))
    require('Enabled A5 ramoops node', tree.get(node + '::status') in (None, b'okay\0', b'ok\0'))
    require('Ramoops reserved range identity',
            tree.get(node + '::reg') == struct.pack('>4I', 0, 0x91400000, 0, 0x100000))
    for name, value in (('record-size', 0x20000), ('console-size', 0x20000),
                        ('ftrace-size', 0x1000), ('pmsg-size', 0x20000),
                        ('ecc-size', 0), ('flags', 1)):
        require('Ramoops exact u32 ' + name, tree.get(node + '::' + name) == struct.pack('>I', value))
    require('Ramoops dump_oops enabled', node + '::no-dump-oops' not in tree)
    require('Ramoops buffered memory matches command line', node + '::unbuffered' not in tree)
    require('Ramoops reserved range has identity mapping', tree.get('/reserved-memory::ranges') == b'')
    # This is a logical allocation check, not permission to write entry markers.
    # The remaining bytes still share a page/cache line with persistent logs.
    require('Ramoops dump/console/ftrace/pmsg allocation fits for all A5 CPU counts',
            all(ramoops_layout(n)['unallocated_tail_bytes'] >= 6 for n in range(1, 9)))
    return checks


def verify_ramoops_boot(tree, options, config_lines):
    """Check header/DT/config inputs; runtime bootloader arguments remain unverified."""
    checks = verify_ramoops_tree(tree)
    def boolean(name):
        rows = [line for line in config_lines if line.startswith(name + '=')
                or line == '# ' + name + ' is not set']
        if len(rows) != 1 or rows[0] not in (name + '=y', '# ' + name + ' is not set'):
            raise ValueError('Missing, duplicate or malformed embedded ' + name)
        return rows[0] == name + '=y'
    if boolean('CONFIG_CMDLINE_FORCE'):
        raise ValueError('CONFIG_CMDLINE_FORCE may override the inspected boot header')
    extend = boolean('CONFIG_CMDLINE_EXTEND')
    rows = [line.split('=', 1)[1] for line in config_lines if line.startswith('CONFIG_CMDLINE=')]
    if len(rows) != 1:
        raise ValueError('Exactly one embedded CONFIG_CMDLINE is required')
    try:
        builtin = json.loads(rows[0])
    except (ValueError, TypeError) as error:
        raise ValueError('Malformed embedded CONFIG_CMDLINE string') from error
    if not isinstance(builtin, str) or '\0' in builtin or not options:
        raise ValueError('Invalid embedded or missing header command line')
    # fdt.c starts with CONFIG_CMDLINE and then appends incoming DT bootargs in
    # EXTEND mode. The actual bootloader may add arguments: require runtime QA.
    effective = builtin.split() + list(options) if extend else list(options)
    if len(' '.join(effective).encode()) >= 2048:
        raise ValueError('Combined A5 command line reaches COMMAND_LINE_SIZE')
    dt_args = [value for key, value in tree.items()
               if key in ('/chosen::bootargs', '/chosen@0::bootargs')]
    if len(dt_args) > 1:
        raise ValueError('Ambiguous chosen bootargs')
    for value in dt_args:
        if not value.endswith(b'\0') or b'\0' in value[:-1]:
            raise ValueError('Malformed chosen bootargs string')
        words = value[:-1].decode().split()
        if any(word.partition('=')[0].startswith('ramoops.')
               or word.partition('=')[0] == 'a5logpart' for word in words):
            raise ValueError('DT bootargs contain persistent-log parameters outside the header')
    expected = {'ramoops.mem_address': 0x91400000, 'ramoops.mem_size': 0x100000,
                'ramoops.record_size': 0x20000, 'ramoops.console_size': 0x20000,
                'ramoops.ftrace_size': 0x1000, 'ramoops.pmsg_size': 0x20000,
                'ramoops.dump_oops': 1, 'ramoops.ecc': 0, 'ramoops.mem_type': 0}
    observed = {}
    for option in effective:
        name, separator, value = option.partition('=')
        if not name.startswith('ramoops.'):
            continue
        if name not in expected or name in observed or not separator:
            raise ValueError('Unknown, duplicate or malformed ramoops parameter: ' + option)
        try:
            observed[name] = int(value, 0)
        except ValueError as error:
            raise ValueError('Invalid ramoops parameter: ' + option) from error
    if observed != expected:
        raise ValueError('Actual boot ramoops parameters do not match the A5 DT fallback')
    for key, value in (('CONFIG_PSTORE', 'y'), ('CONFIG_PSTORE_RAM', 'y'),
                       ('CONFIG_PSTORE_CONSOLE', 'y'), ('CONFIG_PSTORE_PMSG', 'y'),
                       ('CONFIG_NR_CPUS', '8')):
        if [line for line in config_lines if line.startswith(key + '=')] != [key + '=' + value]:
            raise ValueError('Embedded kernel configuration required: ' + key + '=' + value)
    if [word for word in effective if word.partition('=')[0] == 'a5logpart'] != ['a5logpart=1']:
        raise ValueError('Exactly one enabled a5logpart parameter is required')
    checks += ['Header plus embedded command line uniquely matches DT log layout',
               'No persistent-log overrides in chosen bootargs or CONFIG_CMDLINE_FORCE',
               'Embedded pstore frontends and A5 CPU count verified']
    return {'checks': checks, 'layouts': [ramoops_layout(n) for n in range(1, 9)],
            'static_effective_cmdline': ' '.join(effective),
            'runtime_bootloader_arguments_verified': False,
            'runtime_verified': False, 'entry_marker_authorized': False}


def verify_bootloader_symbols(tree):
    """The stock PBAM00 LK resolves these DTBO fixups before entering Linux."""
    baseline = json.loads((Path(__file__).resolve().parents[1] /
                           'src/compat/a5-bootloader-dtbo-symbols.json').read_text())
    required = baseline['symbols']
    for label, path in required.items():
        if tree.get('/__symbols__::' + label) != path.encode() + b'\0':
            raise ValueError('PBAM00 bootloader DTBO symbol missing or changed: ' + label)
        value = tree.get(path + '::phandle', tree.get(path + '::linux,phandle'))
        if value is None or len(value) != 4 or cells(value)[0] in (0, 0xffffffff):
            raise ValueError('PBAM00 DTBO symbol has no valid target phandle: ' + label)
        definitions = {k.rsplit('::', 1)[0] for k, v in tree.items()
                       if k.endswith(('::phandle', '::linux,phandle')) and v == value}
        if definitions != {path}:
            raise ValueError('PBAM00 DTBO target phandle is ambiguous: ' + label)
    return ['PBAM00 bootloader external DTBO fixup symbols and target phandles: '
            + str(len(required))]


def verify_tree(tree):
    checks = verify_bootloader_symbols(tree) + verify_ramoops_tree(tree)
    def require(name, condition):
        if not condition:
            raise ValueError(name)
        checks.append(name)
    handles = {cells(v)[0]: k.split('::')[0] for k, v in tree.items()
               if k.endswith('::phandle')}
    for path, compatible in (
            ('/soc/a5-smsm-ipc@b011008', b'syscon\0'),
            ('/soc/a5-smsm', b'qcom,smsm\0'),
            ('/soc/qcom,wcnss-wlan@0a000000', b'qcom,wcnss_wlan\0'),
            ('/soc/qcom,msm-audio-apr', b'qcom,msm-audio-apr\0'),
            ('/soc/qcom,msm-dai-q6/qcom,msm-dai-q6-be-proxy-rx', b'qcom,msm-dai-q6-dev\0'),
            ('/soc/qcom,msm-dai-q6/qcom,msm-dai-q6-be-proxy-tx', b'qcom,msm-dai-q6-dev\0')):
        require('Real driver compatible ' + path, tree.get(path + '::compatible') == compatible)
        ancestors = ['/' + '/'.join(path.split('/')[1:depth])
                     for depth in range(2, len(path.split('/')) + 1)]
        require('Enabled driver path ' + path, all(
            tree.get(node + '::status') in (None, b'okay\0', b'ok\0') for node in ancestors))
    for path in ('/soc/a5-smsm/apps@0', '/soc/sound'):
        require('Enabled runtime node ' + path,
                tree.get(path + '::status') in (None, b'okay\0', b'ok\0'))
    require('SMSM address cells', cells(tree['/soc/a5-smsm::#address-cells']) == [1])
    require('SMSM size cells', cells(tree['/soc/a5-smsm::#size-cells']) == [0])
    require('SMSM apps state cells', cells(tree['/soc/a5-smsm/apps@0::#qcom,smem-state-cells']) == [1])
    require('SMSM apps state index', cells(tree['/soc/a5-smsm/apps@0::reg']) == [0])
    require('PBAM00 board identity', cells(tree['/::qcom,board-id']) == [11, 1, 18031])
    require('SDM450 identity', cells(tree['/::qcom,msm-id']) == [338, 0])
    require('PMI632 identity', cells(tree['/::qcom,pmic-id']) == [0x10016, 0x25, 0, 0])
    require('Real SMSM IPC MMIO', cells(tree['/soc/a5-smsm-ipc@b011008::reg']) == [0xb011008, 4])
    for host, bit in ((1, 13), (2, 9), (3, 19)):
        value = cells(tree[f'/soc/a5-smsm::qcom,ipc-{host}'])
        require('SMSM outbound doorbell ' + str(host),
                len(value) == 3 and handles.get(value[0]) == '/soc/a5-smsm-ipc@b011008'
                and value[1:] == [0, bit])
    require('No unverified SMSM IRQ consumers', not any(
        k.startswith('/soc/a5-smsm/') and k.endswith('::interrupt-controller') for k in tree))
    wlan = '/soc/qcom,wcnss-wlan@0a000000::'
    value = cells(tree[wlan + 'qcom,smem-states'])
    require('WCNSS apps state bit10', len(value) == 2
            and handles.get(value[0]) == '/soc/a5-smsm/apps@0' and value[1] == 10)
    require('WCNSS tx-enable', tree[wlan + 'qcom,smem-state-names'] == b'tx-enable\0')
    require('ADSP remote PID', cells(tree['/soc/qcom,smem@86300000/qcom,smd-adsp::qcom,remote-pid']) == [2])
    require('APR subsystem', tree['/soc/qcom,msm-audio-apr::qcom,subsys-name'] == b'apr_adsp\0')
    paths = []
    for direction, port in (('rx', 0x2002), ('tx', 0x2003)):
        path = '/soc/qcom,msm-dai-q6/qcom,msm-dai-q6-be-proxy-' + direction
        require('Q6 BE ' + direction, cells(tree[path + '::qcom,msm-dai-q6-dev-id']) == [port])
        paths.append(path)
    names = tree['/soc/sound::asoc-cpu-names'].rstrip(b'\0').split(b'\0')
    refs = cells(tree['/soc/sound::asoc-cpu'])
    require('Sound CPU names/references paired', len(names) == len(refs) == 29)
    baseline = json.loads((Path(__file__).resolve().parents[1] /
                          'src/compat/a5-original-sound-cpu-bindings.json').read_text())
    original = baseline['bindings']
    require('Exactly 27 original sound bindings', len(original) == 27)
    require('Original sound CPU names preserved',
            names[:27] == [entry['name'].encode() for entry in original])
    require('Original sound CPU references preserved',
            [handles.get(value) for value in refs[:27]] == [entry['node'] for entry in original])
    require('Real Q6 backend names', names[-2:] == [b'msm-dai-q6-dev.8194', b'msm-dai-q6-dev.8195'])
    require('Q6 backend symbolic references', [handles.get(v) for v in refs[-2:]] == paths)
    return checks


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('kernel', type=Path)
    parser.add_argument('--report', type=Path, required=True)
    args = parser.parse_args()
    blob = args.kernel.read_bytes()
    image, trees = inspect_kernel(blob)
    selected = [(data, tree) for data, tree in trees
                if tree.get('/::qcom,board-id') == struct.pack('>3I', 11, 1, 18031)]
    if len(selected) != 1:
        raise ValueError('Expected exactly one PBAM00 DTB')
    data, tree = selected[0]
    result = {'status': 'COMPILED_RUNTIME_LINKS_PASSED', 'kernel': str(args.kernel),
              'kernel_sha256': hashlib.sha256(blob).hexdigest(),
              'Image_sha256': hashlib.sha256(image).hexdigest(),
              'DTB_sha256': hashlib.sha256(data).hexdigest(), 'DTB_count': len(trees),
              'checks': verify_tree(tree), 'runtime_verified': False}
    args.report.write_text(json.dumps(result, indent=2) + '\n')
    print(json.dumps(result, indent=2))


if __name__ == '__main__':
    main()
