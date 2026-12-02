#!/usr/bin/env python3
"""Exercise A5 log-layout gates against compiled DTBs and rejection fixtures."""
import argparse
import importlib.util
import json
from pathlib import Path
import struct


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('dtb', 'old-dtb', 'config', 'board-config', 'report'):
        parser.add_argument('--' + name, required=True, type=Path)
    args = parser.parse_args()
    spec = importlib.util.spec_from_file_location('pbam00_runtime',
            Path(__file__).with_name('verify-kernel-runtime-links.py'))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    tree = module.parse_fdt(args.dtb.read_bytes())
    old = module.parse_fdt(args.old_dtb.read_bytes())
    config = args.config.read_text().splitlines()
    options = []
    for line in args.board_config.read_text().splitlines():
        if line.startswith(('BOARD_KERNEL_CMDLINE :=', 'BOARD_KERNEL_CMDLINE +=')):
            options.extend(line.split('=', 1)[1].split())
    results = []

    def accept(name, action):
        action()
        results.append({'name': name, 'expected': 'accept', 'passed': True})

    def reject(name, action):
        try:
            action()
        except (ValueError, KeyError) as error:
            results.append({'name': name, 'expected': 'reject', 'passed': True,
                            'reason': str(error)})
        else:
            raise AssertionError('Gate unexpectedly accepted: ' + name)

    accept('Fresh compiled A5 DTB, including all pre-existing runtime links',
           lambda: module.verify_tree(tree))
    accept('Source command line and real embedded configuration match corrected DTB',
           lambda: module.verify_ramoops_boot(tree, options, config))
    reject('Previously accepted formal DT fallback with 512KiB console',
           lambda: module.verify_tree(old))
    node = '/reserved-memory/ramoops@0x91400000::'
    mutations = [
        ('missing pmsg', node + 'pmsg-size', None),
        ('missing ftrace', node + 'ftrace-size', None),
        ('8-byte historical record-size', node + 'record-size', struct.pack('>2I', 0, 0x20000)),
        ('512KiB console', node + 'console-size', struct.pack('>I', 0x80000)),
        ('single ftrace zone flags', node + 'flags', struct.pack('>I', 0)),
        ('missing explicit flags', node + 'flags', None),
        ('truncated flags', node + 'flags', b'\x01'),
        ('ECC enabled', node + 'ecc-size', struct.pack('>I', 16)),
        ('dump_oops disabled', node + 'no-dump-oops', b''),
        ('unbuffered mapping', node + 'unbuffered', b''),
        ('disabled logger', node + 'status', b'disabled\0'),
        ('disabled parent', '/reserved-memory::status', b'disabled\0'),
        ('wrong address cells', '/reserved-memory::#address-cells', struct.pack('>I', 1)),
        ('wrong reserved range', node + 'reg', struct.pack('>4I', 0, 0x91400000, 0, 0x200000)),
        ('nonidentity parent ranges', '/reserved-memory::ranges', struct.pack('>I', 0)),
        ('second ramoops node', '/reserved-memory/other::compatible', b'ramoops\0'),
    ]
    for name, key, value in mutations:
        changed = dict(tree)
        if value is None:
            changed.pop(key, None)
        else:
            changed[key] = value
        reject(name, lambda t=changed: module.verify_tree(t))
    for name, changed in [
        ('duplicate conflicting console argument', options + ['ramoops.console_size=0']),
        ('duplicate identical console argument', options + ['ramoops.console_size=0x20000']),
        ('missing ftrace argument', [o for o in options if not o.startswith('ramoops.ftrace_size=')]),
        ('implicit mem_type argument', [o for o in options if not o.startswith('ramoops.mem_type=')]),
        ('unknown ramoops argument', options + ['ramoops.flags=1']),
        ('duplicate a5logpart', options + ['a5logpart=1']),
    ]:
        reject(name, lambda o=changed: module.verify_ramoops_boot(tree, o, config))
    for key, value in [('CONFIG_NR_CPUS', '16'), ('CONFIG_PSTORE_RAM', 'm'),
                       ('CONFIG_PSTORE_CONSOLE', 'n'), ('CONFIG_PSTORE_PMSG', 'n')]:
        changed = [key + '=' + value if line.startswith(key + '=') else line for line in config]
        reject('wrong embedded ' + key,
               lambda c=changed: module.verify_ramoops_boot(tree, options, c))
    for name, changed in [
        ('embedded conflicting ramoops override',
         ['CONFIG_CMDLINE="ramoops.mem_address=0x90000000 a5logpart=0"'
          if line.startswith('CONFIG_CMDLINE=') else line for line in config]),
        ('embedded forced command line',
         ['CONFIG_CMDLINE_FORCE=y' if line == '# CONFIG_CMDLINE_FORCE is not set'
          else line for line in config]),
        ('duplicate embedded command line', config + ['CONFIG_CMDLINE=""']),
        ('malformed embedded command line',
         ['CONFIG_CMDLINE=not-a-string' if line.startswith('CONFIG_CMDLINE=')
          else line for line in config]),
    ]:
        reject(name, lambda c=changed: module.verify_ramoops_boot(tree, options, c))
    changed = dict(tree)
    changed['/chosen::bootargs'] = b'ramoops.console_size=0 a5logpart=0\0'
    reject('DT chosen log override', lambda: module.verify_ramoops_boot(changed, options, config))
    layout = module.ramoops_layout(8)
    assert (layout['dump_count'], layout['dump_zone_bytes'], layout['console_start'],
            layout['ftrace_start'], layout['pmsg_start'], layout['allocated_end']) == (
                5, 0x26332, 0xbeffa, 0xdeffa, 0xdfffa, 0xffffa)
    assert all(module.ramoops_layout(n)['unallocated_tail_bytes'] >= 6 for n in range(1, 9))
    results.append({'name': 'Exact ram.c boundaries for eight CPUs and fit for one through eight',
                    'passed': True})
    report = {'status': 'A5_RAMOOPS_GATE_FIXTURES_PASSED', 'tests': results,
              'test_count': len(results), 'layout_eight_cpus': layout,
              'kernel_built': False, 'phone_operations': False, 'runtime_verified': False,
              'entry_marker_authorized': False}
    args.report.write_text(json.dumps(report, indent=2) + '\n')
    print(report['status'], len(results))


if __name__ == '__main__':
    main()
