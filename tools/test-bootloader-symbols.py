#!/usr/bin/env python3
"""Exercise the real PBAM00 DTBO symbol gate with compiled passing/failing bases."""
import argparse
import importlib.util
import json
from pathlib import Path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--good-dtb', type=Path, required=True)
    parser.add_argument('--bad-dtb', type=Path, required=True)
    parser.add_argument('--report', type=Path, required=True)
    args = parser.parse_args()
    spec = importlib.util.spec_from_file_location('pbam00_runtime',
            Path(__file__).with_name('verify-kernel-runtime-links.py'))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    good = module.parse_fdt(args.good_dtb.read_bytes())
    bad = module.parse_fdt(args.bad_dtb.read_bytes())
    results = [{'case': 'complete compiled base', 'checks': module.verify_bootloader_symbols(good)}]

    def reject(name, tree):
        try:
            module.verify_bootloader_symbols(tree)
        except ValueError as error:
            results.append({'case': name, 'rejected': True, 'reason': str(error)})
        else:
            raise AssertionError('Gate accepted invalid bootloader input: ' + name)

    reject('actual previously failing compiled base', bad)
    for label in ('soc', 'tlmm', 'mdss_mdp', 'pmi632_vadc'):
        tree = dict(good)
        tree.pop('/__symbols__::' + label)
        reject('removed overlay symbol ' + label, tree)
    tree = dict(good)
    tree['/__symbols__::tlmm'] = good['/__symbols__::soc']
    reject('label redirected to a different node', tree)
    target = good['/__symbols__::tlmm'].rstrip(b'\0').decode()
    tree = dict(good)
    tree.pop(target + '::phandle', None)
    tree.pop(target + '::linux,phandle', None)
    reject('symbol target without phandle', tree)
    tree = dict(good)
    tree['/invalid-extra-node::phandle'] = good[target + '::phandle']
    reject('ambiguous target phandle', tree)
    args.report.write_text(json.dumps({'cases': results, 'device_operations': False,
        'scope': 'Host gate regression tests; real boot remains separately required'}, indent=2) + '\n')
    print('PBAM00 bootloader symbol gate: ' + str(len(results)) + ' cases passed')


if __name__ == '__main__':
    main()
