#!/usr/bin/env python3
"""Stage only this standalone A5 device flavor into a clean pinned Fox tree."""
from pathlib import Path
import argparse
import hashlib
import json
import shutil
import subprocess

DEVICE = Path(__file__).resolve().parents[1]
PINS = {
    'bootable/recovery': '8cd9df2b4cbbbf99acc3182faaa8d0f10cee9779',
    'vendor/recovery': '1998cfcaca9bb247ea20d587e565676faa281de9',
    'build/make': '1b692e2248609f50a27c48cce53b7445cecdcfc5',
}


def git(path, *args):
    return subprocess.check_output(['git', '-C', str(path), *args], text=True).strip()


def verify_assets():
    manifest = json.loads((DEVICE / 'prebuilt/assets.json').read_text())
    for relative, expected in manifest['files'].items():
        path = DEVICE / relative
        if path.is_symlink() or not path.is_file():
            raise ValueError('missing standalone asset: ' + relative)
        actual = hashlib.sha256(path.read_bytes()).hexdigest()
        if actual != expected['sha256'] or path.stat().st_size != expected['bytes']:
            raise ValueError('standalone asset differs: ' + relative)
    return manifest


def stage(tree, check_only=False):
    tree = tree.absolute()
    target = tree / 'device/oppo/PBAM00'
    if not check_only and (target.exists() or target.is_symlink()):
        raise ValueError('use a clean tree with no existing device/oppo/PBAM00')
    verify_assets()
    commits = {}
    for relative, expected in PINS.items():
        repo = tree / relative
        actual = git(repo, 'rev-parse', 'HEAD')
        if actual != expected:
            raise ValueError(relative + ' is not at the audited base commit')
        if git(repo, 'status', '--porcelain', '--untracked-files=normal'):
            raise ValueError(relative + ' contains changes, preserve it and use a clean tree')
        commits[relative] = actual
    adb = tree / 'packages/modules/adb'
    if git(adb, 'status', '--porcelain', '--untracked-files=normal'):
        raise ValueError('packages/modules/adb contains changes, use unmodified adbd')
    commits['packages/modules/adb'] = git(adb, 'rev-parse', 'HEAD')
    if not (tree / 'vendor/twrp/config/common.mk').is_file():
        raise ValueError('clean base lacks the native vendor/twrp product config')
    if not check_only:
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copytree(DEVICE, target, ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
    report = {'device': str(target), 'base_commits': commits,
              'common_source_modified': False, 'device_copied': not check_only,
              'build_started': False}
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--tree', type=Path, required=True)
    parser.add_argument('--check', action='store_true', help='validate only, without copying the device')
    args = parser.parse_args()
    stage(args.tree, args.check)
