#!/usr/bin/env python3
"""Build a boot-only A5 stage probe using the matching PixelOS Soong objects."""
from pathlib import Path
import argparse, gzip, hashlib, json, os, runpy, shlex, struct, subprocess, tempfile, tarfile
ap = argparse.ArgumentParser()
ap.add_argument('prior', type=Path, help='Verified PBAM00 PixelOS boot.img or a pinned probe directory')
ap.add_argument('dest', type=Path)
ap.add_argument('--kernel-out', type=Path)
ap.add_argument('--startup-reference', type=Path, help='Require the cmdline and init diagnostic mode of a verified startup manifest')
ap.add_argument('--cache-trace', action='store_true')
ap.add_argument('--init-policy-log', action='store_true', help='Link a diagnostic system init logger; stage it through boot-only binds')
ap.add_argument('--init-execveat', action='store_true', help='Use the kernel fd-based exec ABI for the diagnostic remounter handoff')
ap.add_argument('--graphics-bundle', type=Path, help='Hash-indexed output of build-ack-graphics.py; embedded in the boot init')
ap.add_argument('--policy-bundle', type=Path, help='Hash-indexed enforcing policy from build-ack-policy.py; separate cache layer')
ap.add_argument('--drm-atomic-debug', action='store_true', help='Enable driver/KMS/atomic rejection logs for the A5 display probe')
ap.add_argument('--no-fbdev-console', action='store_true',
                help='Avoid the early blank fbdev modeset; retain Android DRM/KMS display')
ap.add_argument('--quiet-console', action='store_true',
                help='Suppress verbose UART output during PixelOS startup; retain cache kmsg snapshots')
ap.add_argument('--archived-cache', type=Path, help='Verified host tar archive; reclaim matching old 8MiB cache traces at first stage')
ap.add_argument('--archived-cache-resources', type=Path, help='Host-verified cache resource TAR; reclaim exact allowlisted obsolete renderer/policy files')
ap.add_argument('--archived-bootlog', type=Path, help='Verified decode-bootlog archive directory; issue one exact old-bank ACK in first stage')
ap.add_argument('--unlimited-kmsg', action='store_true',
                help='Keep userspace shutdown/fatal diagnostics in kmsg for this ACK probe')
ap.add_argument('--boot-cpus', type=int, choices=(4, 8), default=8, help='Diagnostic CPU limit for the uninitialized PBAM00 second cluster')
ap.add_argument('--bootguard-seconds', type=int, choices=(80, 300), default=80)
ap.add_argument('--adreno', action='store_true', help='Validate exact A5 Adreno506 enablement and signed ZAP firmware name')
ap.add_argument('--modem', action='store_true', help='Validate the exact PBAM00 MSS/QRTR board-node additions')
ap.add_argument('--wcnss', action='store_true', help='Validate the exact PBAM00 WCN3660B board-node additions')
ap.add_argument('--cpu-boot-clock', action='store_true', help='Validate the bounded PBAM00 second-cluster auxiliary clock handoff')
ap.add_argument('--cpu-clock-snapshot', action='store_true', help='Validate the exact A5 read-only clock snapshot DT node')
ap.add_argument('--qsee-shm', action='store_true', help='Check the PBAM00 QSEE shared-memory DT addition')
a = ap.parse_args()
if a.policy_bundle and not a.graphics_bundle:
    ap.error('--policy-bundle requires --graphics-bundle')
if a.init_execveat and not a.init_policy_log:
    ap.error('--init-execveat requires --init-policy-log')
if a.cpu_boot_clock and (not a.cpu_clock_snapshot or a.boot_cpus != 8):
    ap.error('--cpu-boot-clock requires --cpu-clock-snapshot and eight CPUs')
if a.cpu_clock_snapshot and not a.qsee_shm:
    ap.error('--cpu-clock-snapshot requires --qsee-shm')
if a.adreno and not a.qsee_shm:
    ap.error('--adreno requires --qsee-shm and its strict board DT check')
if a.modem and not a.wcnss:
    ap.error('--modem requires --wcnss and the existing strict board DT check')
if a.wcnss and not a.qsee_shm:
    ap.error('--wcnss requires --qsee-shm and its strict board DT check')
if a.qsee_shm and not a.kernel_out:
    ap.error('--qsee-shm requires --kernel-out')
prior, dest = a.prior.resolve(), a.dest.resolve()
tools = Path(__file__).resolve().parent
android = Path(os.environ.get('ANDROID_BUILD_TOP') or '/root/sheng-pixelos/android').resolve()
os.chdir(android)
sha = lambda data: hashlib.sha256(data).hexdigest()
img = 'ack-7.3-PBAM00-probe.raw.img'
helper = runpy.run_path(str(tools/'prepare-ack-probe.py'))
formal = prior.is_file()
base_dtb = 'e56bdd09e39fd45f6bd23d2581c40310e7914beb91b124c57f846859de0e3f94'
if formal:
    if not a.kernel_out:
        ap.error('packing from PixelOS boot.img requires --kernel-out')
    old = prior.read_bytes()
    source_sha = sha(old)
    if source_sha != 'e8289fb032015495e07b16b5b3a0cb201669af3a6e704c551684d0515204ab03':
        ap.error('unrecognized PBAM00 base boot.img')
    m = dict(source_boot_sha256=source_sha, source_ramdisk_sha256='497c289784fbfc5cab1617d07ecd05f1e9742f38e4215170c9095d15ae18e08e',
             cmdline=helper['ACK_PROBE_CMDLINE'], bootguard_seconds=80, intended_partition='boot/mmcblk0p27',
             kernel_release='7.3.0-peiyuesheng-OPPOA5-kernel', dtb_sha256=base_dtb)
else:
    old = (prior / img).read_bytes()
    m = json.loads((prior/'manifest.json').read_text())
    assert sha(old) == m['image_sha256'] == '1d072e96ee7ab2a2b48dac330985a053162d0372fe56b0bca7bbb658dc2e6707'
    m['prior_probe_sha256'] = m['image_sha256']
ks, ka, rs, ra, ss, sa, tags, page, ver, osbits = struct.unpack_from('<10I', old, 8)
assert (ka,ra,ss,sa,tags,page,ver)==(0x80008000,0x81000000,0,0,0x80000100,2048,0)
k = old[page:page+ks]
if not formal:
    assert sha(k) == m['kernel_sha256']
start = ((page + ks + page-1)//page)*page
rd = old[start:start+rs]
assert sha(rd) == m['source_ramdisk_sha256' if formal else 'ramdisk_sha256']
if a.kernel_out:
    kout = a.kernel_out.resolve()
    config = (kout/'.config').read_text().splitlines()
    for setting in ('CONFIG_TMPFS_XATTR=y','CONFIG_EXT4_FS=y','CONFIG_F2FS_FS=y','CONFIG_SECURITY_SELINUX=y','CONFIG_MODVERSIONS=y'):
        assert setting in config, setting
    release=(kout/'include/config/kernel.release').read_text().strip()
    assert release==m['kernel_release']
    compressed=(kout/'arch/arm64/boot/Image.gz').read_bytes()
    image=(kout/'arch/arm64/boot/Image').read_bytes()
    dtb=(kout/'arch/arm64/boot/dts/qcom/sdm450-oppo-a5-lk.dtb').read_bytes()
    if a.qsee_shm:
        # LK applies a signed overlay to this tree. Accept only the one new
        # A5 DMA pool, including its exact size, range and reuse policy.
        pool = '/reserved-memory/a5-qsee-shm'
        with tempfile.TemporaryDirectory(prefix='pbam00-dtb-') as work:
            path = Path(work) / 'candidate.dtb'
            path.write_bytes(dtb)
            def get(*args):
                return subprocess.check_output(['fdtget', *args], text=True).strip()
            assert set(get('-p', str(path), pool).split()) == {
                'compatible', 'reusable', 'size', 'alignment', 'alloc-ranges'}
            assert not get('-l', str(path), pool)
            assert get('-t', 's', str(path), pool, 'compatible') == 'shared-dma-pool'
            for prop, values in {'size': [0, 0x1000000], 'alignment': [0, 0x400000],
                                 'alloc-ranges': [0, 0x80000000, 0, 0x80000000],
                                 'reusable': []}.items():
                assert [int(v, 16) for v in get('-t', 'x', str(path), pool, prop).split()] == values
            subprocess.run(['fdtput', '-r', str(path), pool], check=True)
            if 'CONFIG_QCOM_TSENS=y' in config:
                from ack_thermal import validate_thermal
                m['soc_thermal'] = validate_thermal(path, config)
            if a.cpu_clock_snapshot:
                clock = '/soc@0/cpu-clock-snapshot@b116000'
                assert set(get('-p', str(path), clock).split()) == {'compatible', 'reg'}
                assert not get('-l', str(path), clock)
                assert get('-t', 's', str(path), clock, 'compatible') == 'oppo,pbam00-cpu-clock-snapshot'
                snapshot_regs = [int(v,16) for v in get('-t','x',str(path),clock,'reg').split()]
                original_regs = [0xb116000,0x1c,0xb111050,8,0xb011050,8,0xb1d1050,8]
                dvfs_regs = original_regs + [0xa4000,0x250,0xb1d2900,0x31c,0x19461d4,8]
                assert snapshot_regs in (original_regs, dvfs_regs), 'unexpected clock/DVFS snapshot resource'
                if snapshot_regs == dvfs_regs:
                    m['read_only_cpu_dvfs_snapshot'] = 'CPR voltage/speed fields, SAW and MEM_ACC; no writes'
                    apc = '/soc@0/spmi@200f000/pmic@1/apc-pmic-snapshot@2000'
                    pmic = '/soc@0/spmi@200f000/pmic@1'
                    assert get('-t','s',str(path),pmic,'compatible') == 'oppo,pbam00-pm8953-apc qcom,pm8953 qcom,spmi-pmic'
                    assert get('-t','x',str(path),pmic,'reg') == '1 0'
                    subprocess.run(['fdtput','-t','s',str(path),pmic,'compatible','qcom,pm8953','qcom,spmi-pmic'],check=True)
                    assert set(get('-p',str(path),apc).split()) == {'compatible','reg'}
                    assert get('-t','s',str(path),apc,'compatible') == 'oppo,pbam00-apc-pmic-snapshot'
                    assert get('-t','x',str(path),apc,'reg') == '2000'
                    subprocess.run(['fdtput','-r',str(path),apc],check=True)
                    m['read_only_apc_pmic_snapshot'] = 'PM8953 USID1 S5/S6 type and programmed setpoint; no writes'
                subprocess.run(['fdtput','-r',str(path),clock],check=True)
                m['read_only_cpu_clock_snapshot'] = True
            if a.cpu_boot_clock:
                clock = '/soc@0/cpu-boot-clock@b011050'
                if 'CONFIG_CPUFREQ_DT=y' in config:
                    assert 'CONFIG_CPUFREQ_DT_PLATDEV=y' in config
                    assert set(get('-p', str(path), clock).split()) == {
                        'compatible', 'reg', 'clocks', 'clock-names', 'oppo,c1-syscon',
                        'phandle', '#clock-cells', 'oppo,aux-cpufreq'}
                    def aux_hex(node, prop):
                        return [int(v, 16) for v in get('-t', 'x', str(path), node, prop).split()]
                    assert aux_hex(clock, 'phandle') == [0x60002]
                    assert aux_hex(clock, '#clock-cells') == [1]
                    assert aux_hex(clock, 'oppo,aux-cpufreq') == []
                    for index, address in enumerate(('0', '1', '2', '3', '100', '101', '102', '103')):
                        cpu = '/cpus/cpu@'+address
                        cluster = index // 4
                        assert aux_hex(cpu, 'clocks') == [0x60002, cluster]
                        assert aux_hex(cpu, 'operating-points-v2') == [0x60003 + cluster]
                        subprocess.run(['fdtput', '-d', str(path), cpu, 'clocks', 'operating-points-v2'], check=True)
                    for cluster in (0, 1):
                        table = '/opp-table-c'+str(cluster)
                        assert set(get('-p', str(path), table).split()) == {'compatible', 'opp-shared', 'phandle'}
                        assert get('-t', 's', str(path), table, 'compatible') == 'operating-points-v2'
                        assert aux_hex(table, 'opp-shared') == []
                        assert aux_hex(table, 'phandle') == [0x60003 + cluster]
                        assert set(get('-l', str(path), table).split()) == {'opp-400000000', 'opp-800000000'}
                        for hz in (400000000, 800000000):
                            opp = table+'/opp-'+str(hz)
                            assert set(get('-p', str(path), opp).split()) == {'opp-hz', 'clock-latency-ns'}
                            assert not get('-l', str(path), opp)
                            assert aux_hex(opp, 'opp-hz') == [0, hz]
                            assert aux_hex(opp, 'clock-latency-ns') == [1200000]
                        assert get('-t', 's', str(path), '/__symbols__', 'a5_cpu'+str(cluster)+'_opp') == table
                        subprocess.run(['fdtput', '-r', str(path), table], check=True)
                    assert get('-t', 's', str(path), '/__symbols__', 'a5_cpu_boot_clock') == clock
                    subprocess.run(['fdtput', '-d', str(path), '/__symbols__',
                                    'a5_cpu_boot_clock', 'a5_cpu0_opp', 'a5_cpu1_opp'], check=True)
                    subprocess.run(['fdtput', '-d', str(path), clock,
                                    'phandle', '#clock-cells', 'oppo,aux-cpufreq'], check=True)
                    m['cpu_aux_cpufreq'] = {
                        'clusters': [[0, 1, 2, 3], [4, 5, 6, 7]], 'opp_hz': [400000000, 800000000],
                        'source': 'existing fixed GPLL0, per-cluster dividers',
                        'voltage_cci_cpu_pll': 'unchanged; full CPR/high OPPs pending'}
                assert set(get('-p', str(path), clock).split()) == {'compatible', 'reg', 'clocks', 'clock-names', 'oppo,c1-syscon'}
                assert not get('-l', str(path), clock)
                assert get('-t','s',str(path),clock,'compatible') == 'oppo,pbam00-cpu-boot-clock'
                assert get('-t','s',str(path),clock,'clock-names') == 'aux'
                assert [int(v,16) for v in get('-t','x',str(path),clock,'reg').split()] == [0xb011050,12,0xb111050,12]
                apcs_phandle = int(get('-t','x',str(path),'/soc@0/mailbox@b011000','phandle'),16)
                assert int(get('-t','x',str(path),clock,'oppo,c1-syscon'),16) == apcs_phandle
                gcc_phandle = int(get('-t','x',str(path),'/soc@0/clock-controller@1800000','phandle'),16)
                # GPLL0 is clock index176 in the actual msm8953 clock binding.
                assert [int(v,16) for v in get('-t','x',str(path),clock,'clocks').split()] == [gcc_phandle,176]
                subprocess.run(['fdtput','-r',str(path),clock],check=True)
                m['cpu_boot_clock_handoff'] = 'c1 GPLL0/2, 400MHz; no PLL or voltage programming'
            if a.wcnss:
                for option in ('CONFIG_QCOM_WCNSS_PIL=y', 'CONFIG_QCOM_WCNSS_CTRL=y',
                               'CONFIG_CFG80211=y', 'CONFIG_MAC80211=y', 'CONFIG_WCN36XX=y',
                               'CONFIG_BT=y', 'CONFIG_BT_QCOMSMD=y'):
                    assert option in config, option
                # Validate only the measured A5 additions, then recover the exact
                # earlier tree for the existing canonical-hash gate below.
                rpm = '/remoteproc/smd-edge/rpm-requests/regulators'
                radio = '/soc@0/remoteproc@a204000'
                iris = radio + '/iris'
                def value(node, prop):
                    return [int(v, 16) for v in get('-t', 'x', str(path), node, prop).split()]
                def remove(node, *props):
                    subprocess.run(['fdtput', '-d', str(path), node, *props], check=True)
                l5 = value(rpm + '/l5', 'phandle')
                l7 = value(rpm + '/l7', 'phandle')
                vph = value('/regulator-vph-pwr', 'phandle')
                assert value(rpm, 'vdd_l9_l10_l17_l18_l22-supply') == vph
                for name, ident, low, high in (('l9', 0x50001, 3000000, 3300000),
                                              ('l19', 0x50002, 1200000, 1350000)):
                    node = rpm + '/' + name
                    assert set(get('-p', str(path), node).split()) == {
                        'phandle', 'regulator-min-microvolt', 'regulator-max-microvolt'}
                    assert not get('-l', str(path), node)
                    for prop, expected in (('phandle', ident), ('regulator-min-microvolt', low),
                                           ('regulator-max-microvolt', high)):
                        assert value(node, prop) == [expected], (node, prop)
                    subprocess.run(['fdtput', '-r', str(path), node], check=True)
                remove(rpm, 'vdd_l9_l10_l17_l18_l22-supply')
                assert get('-t', 's', str(path), radio, 'status') == 'okay'
                assert get('-t', 's', str(path), radio, 'firmware-name') == 'wcnss.mdt'
                assert value(radio, 'vddpx-supply') == l5
                remove(radio, 'vddpx-supply', 'firmware-name')
                subprocess.run(['fdtput', '-t', 's', str(path), radio, 'status', 'disabled'], check=True)
                assert get('-t', 's', str(path), iris, 'compatible') == 'qcom,wcn3660b'
                for prop, expected in (('vddxo-supply', l7), ('vddrfa-supply', [0x50002]),
                                       ('vddpa-supply', [0x50001]), ('vdddig-supply', l5)):
                    assert value(iris, prop) == expected, prop
                remove(iris, 'compatible', 'vddxo-supply', 'vddrfa-supply', 'vddpa-supply', 'vdddig-supply')
                m['wcnss_board'] = 'WCN3660B, upstream PIL/SMD; measured A5 supplies and 7MiB firmware region'
            if a.modem:
                for option in ('CONFIG_QCOM_Q6V5_MSS=y', 'CONFIG_QRTR=y',
                               'CONFIG_QRTR_SMD=y', 'CONFIG_QCOM_SYSMON=y'):
                    assert option in config, option
                modem = '/soc@0/remoteproc@4080000'
                assert get('-t', 's', str(path), modem, 'compatible') == 'qcom,msm8953-mss-pil'
                assert get('-t', 's', str(path), modem, 'status') == 'okay'
                assert get('-t', 's', str(path), modem, 'firmware-name').split() == ['mba.mbn', 'modem.mdt']
                assert value(modem, 'reg') == [0x4080000, 0x100, 0x4020000, 0x40]
                assert value(modem, 'pll-supply') == l7
                assert value('/reserved-memory/mpss@86c00000', 'reg') == [0, 0x86c00000, 0, 0x6a00000]
                assert value('/reserved-memory/mba@92000000', 'reg') == [0, 0x92000000, 0, 0x100000]
                assert value(modem + '/mba', 'memory-region') == value('/reserved-memory/mba@92000000', 'phandle')
                assert value(modem + '/mpss', 'memory-region') == value('/reserved-memory/mpss@86c00000', 'phandle')
                remove(modem, 'pll-supply', 'firmware-name')
                subprocess.run(['fdtput', '-t', 's', str(path), modem, 'status', 'disabled'], check=True)
                m['modem_board'] = {'driver': 'qcom,msm8953-mss-pil', 'firmware': ['mba.mbn', 'modem.mdt'],
                    'transport': 'QRTR over real SMD', 'early_auto_boot': False,
                    'mpss_reservation': [0x86c00000, 0x6a00000], 'mba_reservation': [0x92000000, 0x100000],
                    'firmware_loader': 'existing ueventd /firmware/image after mount; no global path override'}
            if a.adreno:
                for option in ('CONFIG_DRM_MSM=y', 'CONFIG_QCOM_IOMMU=y', 'CONFIG_QCOM_SCM=y'):
                    assert option in config, option
                # Built-in DRM requests PM4 before first-stage init can mount
                # vendor. A missing early input stalls display startup for 60s.
                firmware_manifest = kout/'a5-gpu-firmware-inputs.json'
                firmware_data = firmware_manifest.read_bytes()
                firmware_files = json.loads(firmware_data)['files']
                names = {'qcom/a530_pm4.fw', 'qcom/a530_pfp.fw', 'a506_zap.mdt',
                         'a506_zap.b00', 'a506_zap.b01', 'a506_zap.b02'}
                assert {e['name'] for e in firmware_files} == names and len(firmware_files) == len(names)
                assert 'CONFIG_EXTRA_FIRMWARE=' + json.dumps(' '.join(e['name'] for e in firmware_files)) in config
                for entry in firmware_files:
                    firmware = kout/'a5-gpu-firmware'/entry['name']
                    assert not firmware.is_symlink()
                    payload = firmware.read_bytes()
                    assert len(payload) == entry['bytes'] and sha(payload) == entry['sha256']
                    assert payload in image and entry['name'].encode() + b'\0' in image
                m['gpu_builtin_firmware_manifest_sha256'] = sha(firmware_data)
                m['gpu_builtin_firmware_files'] = firmware_files
                gpu = '/soc@0/gpu@1c00000'
                zap = gpu + '/zap-shader'
                assert get('-t', 's', str(path), gpu, 'compatible') == 'qcom,adreno-506.0 qcom,adreno'
                assert get('-t', 'x', str(path), gpu, 'reg') == '1c00000 40000'
                assert get('-t', 's', str(path), gpu, 'status') == 'okay'
                assert get('-t', 's', str(path), zap, 'firmware-name') == 'a506_zap.mdt'
                assert get('-t', 'x', str(path), '/reserved-memory/zap@81800000', 'reg') == '0 81800000 0 2000'
                legacy_gpu = '/soc/qcom,kgsl-3d0@1c00000'
                assert get('-t', 's', str(path), legacy_gpu, 'status') == 'disabled'
                assert get('-t', 's', str(path), legacy_gpu, 'compatible') == 'oppo,pbam00-lk-kgsl-placeholder'
                subprocess.run(['fdtput', '-t', 's', str(path), legacy_gpu, 'compatible',
                                'qcom,kgsl-3d0', 'qcom,kgsl-3d'], check=True)
                m['adreno_legacy_discovery'] = 'disabled LK KGSL placeholder excluded from global MSM GPU search'
                subprocess.run(['fdtput', '-t', 's', str(path), gpu, 'status', 'disabled'], check=True)
                subprocess.run(['fdtput', '-d', str(path), zap, 'firmware-name'], check=True)
                m['adreno_board'] = 'A5 Adreno506, upstream MSM/IOMMU/GCC/SDM450 OPPs; device-signed a506_zap.mdt'
            tianma_nt36525 = False
            if 'CONFIG_TOUCHSCREEN_OPPO_A5_S6D7AT0=y' in config:
                assert 'CONFIG_I2C_QUP=y' in config
                assert b'PBAM00 S6D7AT0 touchscreen\0' in image
                bus = '/soc@0/i2c@78b7000'
                touch = bus + '/touchscreen@48'
                pin = '/soc@0/pinctrl@1000000/touch-irq-default-state'
                def touch_hex(node, prop):
                    return [int(v, 16) for v in get('-t', 'x', str(path), node, prop).split()]
                assert get('-t', 's', str(path), bus, 'compatible') == 'qcom,i2c-qup-v2.2.1'
                assert get('-t', 's', str(path), bus, 'status') == 'okay'
                assert touch_hex(bus, 'clock-frequency') == [400000]
                assert 'dmas' not in get('-p', str(path), bus).split()
                assert 'dma-names' not in get('-p', str(path), bus).split()
                assert set(get('-p', str(path), touch).split()) == {
                    'compatible', 'reg', 'interrupt-parent', 'interrupts',
                    'pinctrl-names', 'pinctrl-0', 'touchscreen-size-x', 'touchscreen-size-y', 'panel'}
                assert not get('-l', str(path), touch)
                assert get('-t', 's', str(path), touch, 'compatible') == 'oppo,pbam00-s6d7at0'
                panel = '/soc@0/display-subsystem@1a00000/dsi@1a94000/panel@0'
                assert 'CONFIG_DRM_PANEL=y' in config
                assert touch_hex(touch, 'panel') == [0x6000a]
                assert touch_hex(panel, 'phandle') == [0x6000a]
                assert get('-t', 's', str(path), panel, 'compatible') == 'oppo,a5-boe-lsi7at0'
                assert get('-t', 's', str(path), '/__symbols__', 'a5_incell_panel') == panel
                # This exact reference is the only new display-tree delta.
                # The canonical hash below still validates every panel setting.
                subprocess.run(['fdtput', '-d', str(path), panel, 'phandle'], check=True)
                subprocess.run(['fdtput', '-d', str(path), '/__symbols__', 'a5_incell_panel'], check=True)
                for prop, expected in [('reg', [0x48]), ('interrupts', [65, 8]),
                                       ('touchscreen-size-x', [720]), ('touchscreen-size-y', [1520]),
                                       ('pinctrl-0', [0x60001])]:
                    assert touch_hex(touch, prop) == expected, prop
                assert touch_hex(touch, 'interrupt-parent') == touch_hex('/soc@0/pinctrl@1000000', 'phandle')
                assert get('-t', 's', str(path), touch, 'pinctrl-names') == 'default'
                assert set(get('-p', str(path), pin).split()) == {
                    'pins', 'function', 'drive-strength', 'bias-pull-up', 'input-enable', 'phandle'}
                assert not get('-l', str(path), pin)
                assert get('-t', 's', str(path), pin, 'pins') == 'gpio65'
                assert get('-t', 's', str(path), pin, 'function') == 'gpio'
                for prop, expected in [('drive-strength', [8]), ('phandle', [0x60001]),
                                       ('bias-pull-up', []), ('input-enable', [])]:
                    assert touch_hex(pin, prop) == expected, prop
                assert get('-t', 's', str(path), '/__symbols__', 'a5_touch_irq_default') == pin
                # Reverse only the validated input delta for the unchanged
                # signed-LK/display canonical-tree check below.
                subprocess.run(['fdtput', '-r', str(path), touch, pin], check=True)
                subprocess.run(['fdtput', '-d', str(path), '/__symbols__', 'a5_touch_irq_default'], check=True)
                subprocess.run(['fdtput', '-d', str(path), bus, 'clock-frequency'], check=True)
                subprocess.run(['fdtput', '-t', 's', str(path), bus, 'status', 'disabled'], check=True)
                subprocess.run(['fdtput', '-t', 'x', str(path), bus, 'dmas', '5c', '8', '5c', '9'], check=True)
                subprocess.run(['fdtput', '-t', 's', str(path), bus, 'dma-names', 'tx', 'rx'], check=True)
                m['touchscreen_board'] = 'PBAM00 S6D7AT0 AC7A70, QUP3 PIO/0x48, GPIO65 low IRQ, 720x1520; DRM panel follower owns initialization after shared reset'
            elif 'CONFIG_TOUCHSCREEN_OPPO_A5_NT36525=y' in config:
                tianma_nt36525 = True
                assert 'CONFIG_SPI_QUP=y' in config
                assert 'CONFIG_TOUCHSCREEN_OPPO_A5_S6D7AT0=y' not in config
                assert 'CONFIG_DRM_PANEL=y' in config
                assert b'PBAM00 NT36525 touchscreen\0' in image
                assert b'oppo,a5-tianma-nt36525\0' in image
                def nvt_hex(node, prop):
                    return [int(v, 16) for v in get('-t', 'x', str(path), node, prop).split()]
                panel = '/soc@0/display-subsystem@1a00000/dsi@1a94000/panel@0'
                timing = panel + '/display-timings/timing0'
                i2c_bus = '/soc@0/i2c@78b7000'
                spi_bus = '/soc@0/spi@78b7000'
                touch = spi_bus + '/touchscreen@0'
                pin_irq = '/soc@0/pinctrl@1000000/touch-irq-default-state'
                pin_rst = '/soc@0/pinctrl@1000000/touch-reset-default-state'
                assert get('-t', 's', str(path), panel, 'compatible') == 'oppo,a5-tianma-nt36525'
                assert nvt_hex(panel, 'oppo,max-brightness') == [2047]
                assert nvt_hex(panel, 'oppo,dcs-max-brightness') == [0x07ff]
                assert nvt_hex(panel, 'oppo,reset-sequence') == [0, 15, 1, 5, 0, 15]
                assert sha(bytes(nvt_hex(panel, 'oppo,dsi-on-command'))) == (
                    '0cc2c3a3b94529f5661f2f7e05f5d8509669aa35fd99d970c70a5f589fc34054')
                assert sha(bytes(nvt_hex(panel, 'oppo,dsi-off-command'))) == (
                    '9be6e1513556193b585a3d009f2bd0c0f1e2d6acd6f976c26008462234d9fcb1')
                for prop, expected in [('clock-frequency', [90081600]), ('hactive', [720]),
                                       ('hfront-porch', [200]), ('hback-porch', [40]),
                                       ('hsync-len', [20]), ('vactive', [1520]),
                                       ('vfront-porch', [6]), ('vback-porch', [4]),
                                       ('vsync-len', [2])]:
                    assert nvt_hex(timing, prop) == expected, prop
                assert get('-t', 's', str(path), i2c_bus, 'status') == 'disabled'
                assert 'touchscreen@48' not in get('-l', str(path), i2c_bus).split()
                assert get('-t', 's', str(path), spi_bus, 'status') == 'okay'
                assert 'dmas' not in get('-p', str(path), spi_bus).split()
                assert 'dma-names' not in get('-p', str(path), spi_bus).split()
                assert get('-t', 's', str(path), touch, 'compatible') == 'oppo,pbam00-nt36525'
                assert nvt_hex(touch, 'reg') == [0]
                assert nvt_hex(touch, 'spi-max-frequency') == [16000000]
                assert nvt_hex(touch, 'panel') == nvt_hex(panel, 'phandle')
                assert nvt_hex(touch, 'interrupts') == [65, 2]
                assert nvt_hex(touch, 'interrupt-parent') == nvt_hex('/soc@0/pinctrl@1000000', 'phandle')
                assert nvt_hex(touch, 'reset-gpios')[1:] == [99, 1]
                assert get('-t', 's', str(path), touch, 'firmware-name') == 'tp/18031/FW_NF_NT36525_TIANMA.bin'
                assert nvt_hex(touch, 'touchscreen-size-x') == [720]
                assert nvt_hex(touch, 'touchscreen-size-y') == [1520]
                assert get('-t', 's', str(path), pin_irq, 'pins') == 'gpio65'
                assert get('-t', 's', str(path), pin_rst, 'pins') == 'gpio99'
                assert 'CONFIG_BACKLIGHT_OPPO_A5_KTD3136=y' in config
                i2c2_bus = '/soc@0/i2c@78b6000'
                ktd = i2c2_bus + '/backlight@36'
                assert get('-t', 's', str(path), i2c2_bus, 'status') == 'okay'
                assert nvt_hex(i2c2_bus, 'clock-frequency') == [400000]
                assert 'dmas' not in get('-p', str(path), i2c2_bus).split()
                assert 'dma-names' not in get('-p', str(path), i2c2_bus).split()
                assert get('-t', 's', str(path), ktd, 'compatible') == 'oppo,a5-ktd3136'
                assert nvt_hex(ktd, 'reg') == [0x36]
                assert nvt_hex(ktd, 'enable-gpios')[1:] == [46, 0]
                assert nvt_hex(ktd, 'panel') == nvt_hex(panel, 'phandle')
                m['touchscreen_board'] = 'PBAM00 (18031) Tianma NT36525, QUP3 SPI PIO/16MHz, GPIO65 falling IRQ, GPIO99 reset, FW_NF_NT36525_TIANMA.bin; raw 11-bit DCS 0x51 (max 0x07ff) + KTD3136 I2C2@0x36 GPIO46 PWM backlight'
            if 'CONFIG_BATTERY_OPPO_A5_PMI632=y' in config:
                assert 'CONFIG_OPPO_A5_ADC5=y' in config
                assert b'PBAM00 physical battery:' in image
                battery_validator = runpy.run_path(str(tools/'validate-ack-battery-dtb.py'))
                m['battery_board'] = battery_validator['validate_and_strip'](path)
            if not tianma_nt36525:
                canonical = ['dtc', '-qqq', '-s', '-I', 'dtb', '-O', 'dtb']
                # Hash of the sorted LK tree from the previously verified display probe,
                # before adding the dedicated QSEE shared-memory pool.
                assert sha(subprocess.check_output(canonical, input=path.read_bytes())) == (
                    '759bdd25de6ef472accb7f39da8058e8bfe5175c981fd76f32438deeef4d9591'), 'unexpected additional DT changes'
        m['prior_dtb_sha256'] = m['dtb_sha256']
        m['dtb_sha256'] = sha(dtb)
    assert sha(dtb)==m['dtb_sha256'] and gzip.decompress(compressed)==image and release.encode() in image
    m['lk_fdt_clearance_bytes']=helper['check_lk_image'](image)
    k=compressed+dtb; ks=len(k); start=((page+ks+page-1)//page)*page
    m['kernel_sha256']=sha(k)
entries = helper['cpio_read'](gzip.decompress(rd))
assert [name for name,_,_ in entries].count('init')==1
assert [name for name,_,_ in entries].count('a5diag') == (0 if formal else 1)
if formal:
    fstab = (tools.parent/'rootdir/fstab.qcom').read_bytes()
    originals = [body for name, _, body in entries if name == 'fstab.qcom']
    assert len(originals) == 1 and originals[0].replace(
        b'/soc/7824900.sdhci/', b'/soc@0/7824900.mmc/') == fstab
    entries = [(name, fields, fstab if name == 'fstab.qcom' else body) for name, fields, body in entries]

# The current device tree keeps bootinit under src/. Older Soong builds
# used bootinit at the device root. Match the installed source layout so a
# stale object directory from the other layout cannot be selected.
device = Path('device/oppo/PBAM00')
module_dirs = [path for path in (device/'src/bootinit', device/'bootinit')
               if (path/'Android.bp').is_file() and (path/'metadata_exec.cpp').is_file()]
if len(module_dirs) != 1:
    ap.error(f'expected one PBAM00 bootinit source directory, found {module_dirs}')
module_dir = module_dirs[0]
intermediates = Path('out/soong/.intermediates') / module_dir / 'init_first_stage.pbam00'
objects = list(intermediates.glob('android_ramdisk_arm64*/obj/**/metadata_exec.o'))
if len(objects) != 1:
    ap.error(f'expected one arm64 ramdisk metadata object under {intermediates}, found {len(objects)}')
obj = objects[0]
base = intermediates / obj.relative_to(intermediates).parts[0]
link = base/'unstripped/init'
with tempfile.TemporaryDirectory(prefix='a5-pixelos-stage-') as tmp:
    tmp = Path(tmp)
    commands = subprocess.check_output(['prebuilts/build-tools/linux-x86/bin/ninja','-f','out/combined-custom_PBAM00.ninja','-t','commands','-s',str(obj),str(link)],text=True).splitlines()
    assert len(commands)==2
    new_obj = str(tmp/'metadata_exec.o')
    cc = shlex.split(commands[0]); assert cc[0]=='PWD=/proc/self/cwd' and cc[-1]==str(module_dir/'metadata_exec.cpp')
    cc[-1] = str(tools.parent/'src/bootinit/metadata_exec.cpp')
    if a.archived_cache:
        import re
        archive = a.archived_cache.resolve()
        plan = []
        with tarfile.open(archive) as saved:
            for member in saved:
                if not member.name.endswith('/late-kernel.bin'):
                    continue
                assert re.fullmatch(r'a5-pixelos-[a-f0-9]{8}(?:-[a-f0-9]{4}){3}-[a-f0-9]{12}/late-kernel.bin', member.name)
                assert member.isfile() and member.size == 8*1024*1024
                plan.append(sha(saved.extractfile(member).read()) + '  ' + member.name)
        assert 1 <= len(plan) <= 8 and len(set(plan)) == len(plan)
        definition = tmp/'ack-archive-input.hpp'
        definition.write_text('#define PBAM00_ACK_ARCHIVED_CACHE ' + json.dumps('\n'.join(plan)+'\n') + '\n')
        cc[-1:-1] = ['-include', str(definition)]
        m['archived_cache_input_sha256'] = sha(archive.read_bytes())
        m['archived_cache_reclaim_plan'] = plan

    if a.archived_bootlog:
        archive = a.archived_bootlog.resolve()
        raw = (archive/'logdump-tail.bin').read_bytes()
        saved = json.loads((archive/'manifest.json').read_text())
        decoded = runpy.run_path(str(tools/'decode-bootlog.py'))['inspect'](raw)
        assert saved['sha256'] == decoded['sha256'] == sha(raw)
        assert saved['banks'] == decoded['banks']
        records = [r for r in saved['records'] if r['valid']]
        assert records
        for record in records:
            payload = raw[record['offset']+4096:record['offset']+4096+record['length']]
            assert (archive/record['payload_file']).read_bytes() == payload
            assert sha(payload) == record['payload_sha256']
        banks = sorted((b for b in decoded['banks'] if b.get('state') == 'protected' and 'ack_token' in b),
                       key=lambda b: (b['generation'], b['bank']))
        assert banks, 'No archived protected bank eligible for exact ACK'
        token = banks[0]['ack_token']
        definition = tmp/'ack-bootlog-input.hpp'
        definition.write_text('#define PBAM00_ACK_ARCHIVED_BOOTLOG_TOKEN ' + json.dumps(token+'\n') +
            '\n#define PBAM00_ACK_ARCHIVED_BOOTLOG_SHA256 ' + json.dumps(sha(raw)) + '\n')
        cc[-1:-1] = ['-include', str(definition)]
        m['archived_bootlog_sha256'] = sha(raw)
        m['archived_bootlog_ack_token'] = token

    if a.archived_cache_resources:
        import re
        archive = a.archived_cache_resources.resolve()
        plan = []
        with tarfile.open(archive) as saved:
            for member in saved:
                if not member.isfile():
                    continue
                assert re.fullmatch(r'a5-ack-graphics-[a-f0-9]{64}/upper/(?:lib64/hw/vulkan\.(?:lvp|pastel)\.so|lib(?:64)?/libgallium_dri\.so)|a5-ack-policy-[a-f0-9]{64}/upper/etc/selinux/(?:vendor_sepolicy\.cil|precompiled_sepolicy(?:\.(?:plat|system_ext|product)_sepolicy_and_mapping\.sha256)?)', member.name)
                assert 0 < member.size <= 128*1024*1024
                plan.append(sha(saved.extractfile(member).read())+' '+str(member.size)+' '+member.name)
        assert 1 <= len(plan) <= 32 and len(set(plan)) == len(plan)
        definition = tmp/'ack-archived-resources.hpp'
        definition.write_text('#define PBAM00_ACK_ARCHIVED_CACHE_RESOURCES '+json.dumps('\n'.join(plan)+'\n')+'\n')
        cc[-1:-1] = ['-include', str(definition)]
        m['archived_cache_resources_sha256'] = sha(archive.read_bytes())
        m['archived_cache_resources_plan'] = plan

    init_object = None
    if a.init_policy_log:
        init_base = Path('out/soong/.intermediates/system/core/init/init_second_stage/android_arm64_armv8-a_cortex-a53')
        init_obj = init_base/'obj/system/core/init/main.o'
        init_link = init_base/'unstripped/init'
        init_commands = subprocess.check_output(['prebuilts/build-tools/linux-x86/bin/ninja','-f','out/combined-custom_PBAM00.ninja','-t','commands','-s',str(init_obj),str(init_link)],text=True).splitlines()
        assert len(init_commands) == 2
        init_cc = shlex.split(init_commands[0])
        assert init_cc.pop(0) == 'PWD=/proc/self/cwd'
        init_cc[-1] = str(tools.parent/'src/bootinit/ack_init_logger.cpp')
        init_cc[init_cc.index('-o')+1] = str(tmp/'init_logger.o')
        init_cc[init_cc.index('-MF')+1] = str(tmp/'init_logger.d')
        if a.init_execveat:
            init_cc[-1:-1] = ['-DPBAM00_ACK_INIT_EXECVEAT=1']
            m['diagnostic_remounter_exec'] = 'execveat-AT_EMPTY_PATH'
        init_cc[-1:-1] = ['-Iexternal/boringssl/src/include']
        subprocess.run(init_cc, check=True)
        init_ld = shlex.split(init_commands[1])
        init_rsp = tmp/'system-init.rsp'
        init_rsp.write_text(str(tmp/'init_logger.o')+' '+Path(str(init_link)+'.rsp').read_text())
        init_ld[init_ld.index('@'+str(init_link)+'.rsp')] = '@'+str(init_rsp)
        init_ld[init_ld.index('-o')+1] = str(tmp/'system-init')
        init_ld.append('-Wl,--wrap=security_load_policy,--wrap=security_setenforce,--wrap=selinux_android_restorecon,--wrap=fexecve')
        init_crypto = Path('out/soong/.intermediates/external/boringssl/libcrypto_static/android_arm64_armv8-a_cortex-a53_static/libcrypto_static.a')
        assert init_crypto.is_file()
        init_ld.append(str(init_crypto))
        m['diagnostic_init_crypto_sha256'] = sha(init_crypto.read_bytes())
        subprocess.run(init_ld, check=True)
        subprocess.run([str(Path(init_ld[0]).parent/'llvm-strip'),'--strip-all',str(tmp/'system-init')],check=True)
        m['diagnostic_system_init_sha256'] = sha((tmp/'system-init').read_bytes())
        assembly = tmp/'system-init.S'
        assembly.write_text('.section .rodata.pbam00_ack_init,"a",@progbits\n.global pbam00_ack_init_start\n.global pbam00_ack_init_end\npbam00_ack_init_start:\n.incbin '+json.dumps(str(tmp/'system-init'))+'\npbam00_ack_init_end:\n.section .note.GNU-stack,"",@progbits\n')
        init_object = tmp/'system-init.o'
        subprocess.run([next(v for v in init_cc if Path(v).name in ('clang', 'clang++')), '--target=aarch64-linux-android', '-c', str(assembly), '-o', str(init_object)],check=True)
        cc[-1:-1] = ['-DPBAM00_ACK_INIT_DIAGNOSTIC=1']

    remounter_object = logcat_object = None
    if a.graphics_bundle:
        remounter_base = Path('out/soong/.intermediates/system/core/overlay_remounter/overlay_remounter/android_arm64_armv8-a_cortex-a53')
        remounter_obj = remounter_base/'obj/system/core/overlay_remounter/overlay_remounter.o'
        remounter_link = remounter_base/'unstripped/overlay_remounter'
        remounter_commands = subprocess.check_output(['prebuilts/build-tools/linux-x86/bin/ninja', '-f', 'out/combined-custom_PBAM00.ninja', '-t', 'commands', '-s', str(remounter_obj), str(remounter_link)], text=True).splitlines()
        assert len(remounter_commands) == 2
        remounter_cc = shlex.split(remounter_commands[0])
        assert remounter_cc.pop(0) == 'PWD=/proc/self/cwd'
        remounter_cc[-1] = str(tools.parent/'src/bootinit/ack_overlay_remounter.cpp')
        remounter_cc[-1:-1] = ['-Isystem/core/overlay_remounter']
        remounter_cc[remounter_cc.index('-o')+1] = str(tmp/'remounter.o')
        remounter_cc[remounter_cc.index('-MF')+1] = str(tmp/'remounter.d')
        subprocess.run(remounter_cc, check=True)
        remounter_ld = shlex.split(remounter_commands[1])
        remounter_rsp = tmp/'remounter.rsp'
        remounter_inputs = Path(str(remounter_link)+'.rsp').read_text()
        assert remounter_inputs.split().count(str(remounter_obj)) == 1
        remounter_rsp.write_text(remounter_inputs.replace(str(remounter_obj), str(tmp/'remounter.o')))
        remounter_ld[remounter_ld.index('@'+str(remounter_link)+'.rsp')] = '@'+str(remounter_rsp)
        remounter_ld[remounter_ld.index('-o')+1] = str(tmp/'remounter')
        subprocess.run(remounter_ld, check=True)
        subprocess.run([str(Path(remounter_ld[0]).parent/'llvm-strip'), '--strip-all', str(tmp/'remounter')], check=True)
        m['ack_overlay_remounter_sha256'] = sha((tmp/'remounter').read_bytes())
        assembly = tmp/'remounter.S'
        assembly.write_text('.section .rodata.pbam00_ack_remounter,"a",@progbits\n.global pbam00_ack_remounter_start\n.global pbam00_ack_remounter_end\npbam00_ack_remounter_start:\n.incbin '+json.dumps(str(tmp/'remounter'))+'\npbam00_ack_remounter_end:\n.section .note.GNU-stack,"",@progbits\n')
        remounter_object = tmp/'remounter-resource.o'
        subprocess.run([next(v for v in remounter_cc if Path(v).name in ('clang', 'clang++')), '--target=aarch64-linux-android', '-c', str(assembly), '-o', str(remounter_object)], check=True)
        cc[-1:-1] = ['-DPBAM00_ACK_OVERLAY_REMOUNTER=1']
        # Use the same formal compile/link inputs for the small libc-only
        # A5 launcher; the platform logcat and its shared libraries stay real.
        logcat_cc = remounter_cc.copy()
        logcat_cc[-1] = str(tools.parent/'src/bootinit/ack_logcat.cpp')
        logcat_cc[logcat_cc.index('-o')+1] = str(tmp/'ack-logcat.o')
        logcat_cc[logcat_cc.index('-MF')+1] = str(tmp/'ack-logcat.d')
        subprocess.run(logcat_cc, check=True)
        logcat_ld = remounter_ld.copy()
        logcat_rsp = tmp/'ack-logcat.rsp'
        logcat_rsp.write_text(remounter_inputs.replace(str(remounter_obj), str(tmp/'ack-logcat.o')))
        logcat_ld[logcat_ld.index('@'+str(remounter_rsp))] = '@'+str(logcat_rsp)
        logcat_ld[logcat_ld.index('-o')+1] = str(tmp/'ack-logcat')
        subprocess.run(logcat_ld, check=True)
        subprocess.run([str(Path(logcat_ld[0]).parent/'llvm-strip'), '--strip-all', str(tmp/'ack-logcat')], check=True)
        m['ack_continuous_logcat_sha256'] = sha((tmp/'ack-logcat').read_bytes())
        m['ack_continuous_logcat_source_sha256'] = sha((tools.parent/'src/bootinit/ack_logcat.cpp').read_bytes())
        m['ack_continuous_logcat'] = {'maximum_bytes_per_stream': 524288, 'retained_tail_bytes': 262144, 'general_sync_interval_ms': 100, 'crash_synchronous': True, 'service_filter': 'case-insensitive literal superset, line-level; full crash stream unfiltered', 'platform_reader': '/system/bin/logcat', 'restart_on_capacity': False}
        assembly = tmp/'ack-logcat.S'
        assembly.write_text('.section .rodata.pbam00_ack_logcat,"a",@progbits\n.global pbam00_ack_logcat_start\n.global pbam00_ack_logcat_end\npbam00_ack_logcat_start:\n.incbin '+json.dumps(str(tmp/'ack-logcat'))+'\npbam00_ack_logcat_end:\n.section .note.GNU-stack,"",@progbits\n')
        logcat_object = tmp/'ack-logcat-resource.o'
        subprocess.run([next(v for v in logcat_cc if Path(v).name in ('clang', 'clang++')), '--target=aarch64-linux-android', '-c', str(assembly), '-o', str(logcat_object)], check=True)
        cc[-1:-1] = ['-DPBAM00_ACK_CONTINUOUS_LOGCAT=1']
        # Embed the same A5 ACK rc selected by the formal product.
        early_adb = (tools.parent/'configs/ack/init.pbam00.ack.rc').read_bytes()
        definition = tmp/'ack-early-adb.hpp'
        definition.write_text('#define PBAM00_ACK_EARLY_ADB_RC '+json.dumps(early_adb.decode())+'\n')
        cc[-1:-1] = ['-include', str(definition)]
        m['ack_early_adb_rc_sha256'] = sha(early_adb)

    graphics_object = policy_object = None
    for kind, bundle_arg in [('graphics', a.graphics_bundle), ('policy', a.policy_bundle)]:
        if not bundle_arg:
            continue
        bundle = bundle_arg.resolve()
        graphics_manifest = json.loads((bundle/'manifest.json').read_text())
        files = list(graphics_manifest['files'])
        extra_payloads = {}
        if kind == 'policy':
            assert graphics_manifest['baseline_vendor_cil_reproduced'] and graphics_manifest['neverallow_checks_enabled']
            assert all(e['path'].startswith('vendor/etc/selinux/') for e in files)
            assert {e['path'] for e in files} >= {'vendor/etc/selinux/precompiled_sepolicy', 'vendor/etc/selinux/vendor_sepolicy.cil'}
            if graphics_manifest.get('system_ext_policy_payloads'):
                assert graphics_manifest['system_ext_baseline_cil_reproduced']
                assert graphics_manifest['system_ext_policy_payloads'] == {
                    'vendor/etc/selinux/pbam00_system_ext_sepolicy.cil': 'system/system_ext/etc/selinux/system_ext_sepolicy.cil',
                    'vendor/etc/selinux/pbam00_system_ext_sepolicy_and_mapping.sha256': 'system/system_ext/etc/selinux/system_ext_sepolicy_and_mapping.sha256',
                }
                cc[-1:-1] = ['-DPBAM00_ACK_SYSTEM_EXT_POLICY_BUNDLE=1']
                m['system_ext_policy_payloads'] = graphics_manifest['system_ext_policy_payloads']
        if kind == ('policy' if a.policy_bundle else 'graphics') and m.get('touchscreen_board'):
            # The formal product installs this through device.mk's permission
            # wildcard. Boot-only ACK probes use the same checked source.
            feature_name = 'android.hardware.touchscreen.multitouch.distinct.xml'
            feature_source = Path(__file__).resolve().parent.parent/'configs/permissions'/feature_name
            import xml.etree.ElementTree as ET
            feature_data = feature_source.read_bytes()
            feature_xml = ET.fromstring(feature_data)
            feature_names = {e.attrib['name'] for e in feature_xml.findall('feature')}
            assert feature_xml.tag == 'permissions' and feature_names == {
                'android.hardware.touchscreen', 'android.hardware.touchscreen.multitouch',
                'android.hardware.touchscreen.multitouch.distinct'}
            feature_path = 'vendor/etc/permissions/'+feature_name
            assert not any(e['path'] == feature_path for e in files)
            files.append(dict(path=feature_path, bytes=len(feature_data), sha256=sha(feature_data),
                              mode=0o644, context='u:object_r:vendor_configs_file:s0'))
            extra_payloads[feature_path] = feature_source
            m['touchscreen_features'] = sorted(feature_names)
            m['touchscreen_features_sha256'] = sha(feature_data)
        assert 1 <= len(files) <= 96
        blob = bytearray(b'A5GFX001' + struct.pack('<II', len(files), int(graphics_manifest.get('renderer') in ('swiftshader-diagnostic', 'lavapipe-diagnostic'))))
        seen = set()
        for entry in files:
            path = entry['path']
            assert path.startswith('vendor/') and '..' not in path.split('/') and path not in seen
            seen.add(path)
            source = extra_payloads.get(path, bundle/'root'/path)
            assert not source.is_symlink() and source.is_file()
            data = source.read_bytes()
            assert len(data) == entry['bytes'] and sha(data) == entry['sha256']
            assert entry['mode'] in (0o644, 0o755)
            name, context = path.encode(), entry['context'].encode()
            blob.extend(struct.pack('<IIIQ', len(name), len(context), entry['mode'], len(data)))
            blob.extend(name + context + data)
        assert len(blob) <= 128 * 1024 * 1024
        resource = tmp/(kind+'.bin'); resource.write_bytes(blob)
        assembly = tmp/(kind+'.S')
        symbol = 'pbam00_ack_'+kind
        assembly.write_text('.section .rodata.'+symbol+',"a",@progbits\n'
            '.global '+symbol+'_start\n.global '+symbol+'_end\n'+symbol+'_start:\n.incbin '+
            json.dumps(str(resource))+'\n'+symbol+'_end:\n.section .note.GNU-stack,"",@progbits\n')
        resource_object = tmp/(kind+'.o')
        subprocess.run([next(v for v in cc if Path(v).name in ('clang', 'clang++')), '--target=aarch64-linux-android', '-c', str(assembly), '-o', str(resource_object)], check=True)
        if kind == 'graphics':
            graphics_object = resource_object
            m['graphics_renderer'] = graphics_manifest['renderer']
        else:
            policy_object = resource_object
            m['policy_source_sha256'] = graphics_manifest['source_sha256']
            m['policy_neverallow_checks_enabled'] = True
        cc[-1:-1] = ['-DPBAM00_ACK_'+kind.upper()+'_BUNDLE=1', '-DPBAM00_ACK_'+kind.upper()+'_BUNDLE_SHA256='+json.dumps(sha(blob))]
        m[kind+'_bundle_manifest_sha256'] = sha((bundle/'manifest.json').read_bytes())
        m[kind+'_bundle_sha256'] = sha(blob)
        if a.archived_cache_resources:
            # Never reclaim a file used by either resource selected for this boot.
            current_resource = 'a5-ack-'+kind+'-'+sha(blob)+'/'
            assert not any(item.split(' ', 2)[2].startswith(current_resource)
                           for item in m['archived_cache_resources_plan'])
        m[kind+'_files'] = files
    cc[cc.index('-o')+1] = new_obj; cc[cc.index('-MF')+1]=new_obj+'.d'
    subprocess.run(cc[1:],check=True)
    ld = shlex.split(commands[1]); rsp = Path(str(link)+'.rsp').read_text()
    assert rsp.split().count(str(obj))==1
    (tmp/'link.rsp').write_text(''.join(str(o)+' ' for o in [graphics_object, policy_object, init_object, remounter_object, logcat_object] if o) + rsp.replace(str(obj),new_obj))
    ld[ld.index('@'+str(link)+'.rsp')]='@'+str(tmp/'link.rsp'); ld[ld.index('-o')+1]=str(tmp/'init')
    subprocess.run(ld,check=True)
    subprocess.run([str(Path(ld[0]).parent/'llvm-strip'),'--strip-all',str(tmp/'init')],check=True)
    new_init=(tmp/'init').read_bytes()
    repl=[(name,fields,new_init if name=='init' else data) for name,fields,data in entries if name!='a5diag']
    packed = gzip.compress(helper['cpio_write'](repl),mtime=0)
    assert [(n,b) for n,_,b in helper['cpio_read'](gzip.decompress(packed))]==[(n,b) for n,_,b in repl]
    args = m['cmdline'].removeprefix('rdinit=/a5diag ').split()
    guard = f'a5bootguard={a.bootguard_seconds}'
    old_guard = f"a5bootguard={m['bootguard_seconds']}"
    assert [arg for arg in args if arg.startswith('a5bootguard=')] == [old_guard]
    args[args.index(old_guard)] = guard
    if a.quiet_console:
        assert args.count('initcall_debug') == args.count('loglevel=8') == 1
        args.remove('initcall_debug')
        args[args.index('loglevel=8')] = 'loglevel=4'
    cmd = ' '.join(args)
    if a.cache_trace:
        assert a.kernel_out and b'A5CACHE1 ' in image
        cmd+=' a5cachetrace=1'
    if a.unlimited_kmsg:
        cmd += ' printk.devkmsg=on'
    if a.boot_cpus == 4 or a.drm_atomic_debug or a.no_fbdev_console:
        # Preserve the 512-byte LK bootargs limit: ramoops ECC defaults to zero.
        args = cmd.split()
        assert args.count('ramoops.ecc=0') == 1
        args.remove('ramoops.ecc=0')
        cmd = ' '.join(args)
    if a.boot_cpus == 4:
        cmd += ' maxcpus=4'
        m['diagnostic_maxcpus'] = 4
    if a.drm_atomic_debug:
        cmd += ' drm.debug=0x16'
        m['drm_debug_mask'] = '0x16'
    if a.no_fbdev_console:
        cmd += ' drm_kms_helper.fbdev_emulation=0'
        m['fbdev_emulation'] = False
    assert len(cmd.encode('ascii')) < 512 and guard in cmd.split() and not any(t.startswith('rdinit=') for t in cmd.split())
    (tmp/'kernel').write_bytes(k); (tmp/'rd').write_bytes(packed)
    version='.'.join(str((osbits>>shift)&127) for shift in (25,18,11))
    patch=f'{2000+((osbits>>4)&127):04d}-{osbits&15:02d}'
    subprocess.run(['python3','system/tools/mkbootimg/mkbootimg.py','--header_version','0','--base','0x80000000','--kernel_offset','0x8000','--ramdisk_offset','0x1000000','--second_offset','0','--tags_offset','0x100','--pagesize',str(page),'--kernel',str(tmp/'kernel'),'--ramdisk',str(tmp/'rd'),'--cmdline',cmd,'--os_version',version,'--os_patch_level',patch,'--output',str(tmp/img)],check=True)
    boot=(tmp/img).read_bytes()
    assert boot[page:page+ks]==k and boot[start:start+len(packed)]==packed and boot[64:576].split(b'\0')[0].decode()==cmd and len(boot)<=helper['PARTITION_BYTES']
    if a.startup_reference:
        reference_data = a.startup_reference.resolve().read_bytes()
        reference = json.loads(reference_data)
        from ack_startup_reference import verify
        m['startup_reference_approved_changes'] = verify(m, reference, cmd,
            (tools.parent/'configs/ack/init.pbam00.ack.rc').read_text())
        m['startup_reference_manifest_sha256'] = sha(reference_data)
        m['startup_reference_image_sha256'] = reference['image_sha256']
    raw=boot.ljust(helper['PARTITION_BYTES'],b'\0'); dest.mkdir(exist_ok=False)
    (dest/img).write_bytes(raw); (dest/'ramdisk.gz').write_bytes(packed)
    m.pop('early_logger_sha256', None); m.update(image_sha256=sha(raw),ramdisk_sha256=sha(packed),system_init_sha256=sha(new_init),changed_ramdisk_entries=['fstab.qcom','init'],added_ramdisk_entries=[],bootguard_seconds=a.bootguard_seconds,cmdline=cmd,purpose='PixelOS direct boot, ACK vendor paths and post-mount cache tracing')
    (dest/'manifest.json').write_text(json.dumps(m,indent=2)+'\n'); print(m['image_sha256'])
