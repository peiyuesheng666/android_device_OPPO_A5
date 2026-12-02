#!/usr/bin/env python3
"""Add A5 host scheduling bindings to copies of the official generated graph.

Commands, dependencies and original generated files stay byte-for-byte intact.
The A5 build entry generates the full graph before calling this tool.
"""
import hashlib
import json
import os
import re
import sys
from pathlib import Path

JVM = re.compile(rb'java\.config\.(?:JavaCmd|JavacCmd|KotlincCmd|R8Cmd|D8Cmd|KotlinJarSnapshotterBinary|KotlinKspClientBinary)')
REQUIRED = {'g.java.r8', 'g.java.d8', 'g.java.javac', 'g.java.kotlinc', 'g.java.kaptStubs', 'g.java.turbine'}
BINDING = b'    pool = highmem_pool\n'


def schedule_header(header):
    """Only add pool properties; reject structures requiring manual review."""
    parts = re.split(rb'(?=^rule )', header, flags=re.M)
    selected = []
    result = [parts[0]]
    for block in parts[1:]:
        name = block.split(b'\n', 1)[0][5:].decode('ascii')
        if JVM.search(block):
            pools = re.findall(rb'^[ \t]+pool[ \t]*=[ \t]*([^\r\n]+)', block, re.M)
            if pools and pools != [b'highmem_pool']:
                raise ValueError('Unexpected existing JVM pool: ' + name)
            if not pools:
                first, rest = block.split(b'\n', 1)
                block = first + b'\n' + BINDING + rest
            selected.append(name)
        result.append(block)
    if not REQUIRED <= set(selected):
        raise ValueError('Missing expected JVM rules: ' + repr(sorted(REQUIRED - set(selected))))
    transformed = b''.join(result)
    # No existing bindings on selected rules are expected in this pinned graph.
    # This identity check prevents accidental changes to commands or variables.
    if transformed.replace(BINDING, b'') != header:
        raise ValueError('Graph changed beyond added scheduling properties')
    return transformed, selected


def main():
    root = Path.cwd().resolve()
    if not (root / 'device/oppo/PBAM00/BoardConfig.mk').is_file():
        raise SystemExit('Run in the A5 Android root')
    out = Path(os.environ.get('OUT_DIR', 'out'))
    if out.is_absolute() or '..' in out.parts or any(c.isspace() for c in str(out)):
        raise SystemExit('Review non-local/escaped OUT_DIR')
    if not out.resolve().is_relative_to(root):
        raise SystemExit('Output escaped the Android checkout')
    combined = out / 'combined-custom_PBAM00.ninja'
    source = out / 'soong/build.custom_PBAM00.ninja'
    target = out / 'soong/build.custom_PBAM00.pbam00-host-memory.ninja'
    wrapper = out / 'combined-custom_PBAM00.pbam00-host-memory.ninja'
    if sys.argv[1:] == ['--restore-combined']:
        record = json.loads((out / 'pbam00-host-memory.json').read_text())
        original = record['original_combined'].encode()
        if hashlib.sha256(original).hexdigest() != record['original_combined_sha256']:
            raise ValueError('Original combined graph evidence mismatch')
        current = combined.read_bytes()
        refs = re.findall(rb'^subninja ([^\r\n]+)', current, re.M)
        if current != original and refs != [str(source).encode()]:
            raise ValueError('Unexpected combined graph after execution; preserve for review')
        temporary = combined.with_suffix('.ninja.restore')
        temporary.write_bytes(original)
        temporary.replace(combined)
        print('RESTORED_FULL_COMBINED_GRAPH')
        return
    if sys.argv[1:]:
        raise SystemExit('Unknown arguments')
    expected = [str(out / 'build-custom_PBAM00.ninja'),
                str(out / 'build-custom_PBAM00-package.ninja'), str(source)]
    original = combined.read_bytes()
    refs = re.findall(rb'^subninja ([^\r\n]+)', original, re.M)
    if refs != [p.encode() for p in expected]:
        raise SystemExit('Review changed full combined graph inputs')
    if not re.search(rb'^pool highmem_pool\n depth = 2\n', original, re.M):
        raise SystemExit('Require the measured shared highmem pool depth=2')
    for name in expected:
        if not Path(name).is_file() or Path(name).is_symlink():
            raise SystemExit('Missing/linked graph input: ' + name)
    initial = source.stat()
    before = hashlib.sha256()
    after = hashlib.sha256()
    temp = target.with_suffix('.ninja.tmp')
    header = bytearray()
    with source.open('rb') as src, temp.open('wb') as dst:
        for line in src:
            if line.startswith(b'build '):
                first_build = line
                break
            header.extend(line)
            if len(header) > 4 * 1024 * 1024:
                raise ValueError('Unexpected graph header size')
        else:
            raise ValueError('No graph build statements')
        patched, selected = schedule_header(bytes(header))
        before.update(header)
        after.update(patched)
        dst.write(patched)
        before.update(first_build)
        after.update(first_build)
        dst.write(first_build)
        for chunk in iter(lambda: src.read(8 * 1024 * 1024), b''):
            before.update(chunk)
            after.update(chunk)
            dst.write(chunk)
    final = source.stat()
    if (initial.st_ino, initial.st_size, initial.st_mtime_ns) != (final.st_ino, final.st_size, final.st_mtime_ns):
        raise ValueError('Source graph changed during scheduling copy')
    temp.replace(target)
    wrapper_bytes = original.replace(b'subninja ' + str(source).encode() + b'\n',
                                     b'subninja ' + str(target).encode() + b'\n')
    if wrapper_bytes == original:
        raise ValueError('Combined graph reference was not replaced')
    wrapper_temp = wrapper.with_suffix('.ninja.tmp')
    wrapper_temp.write_bytes(wrapper_bytes)
    wrapper_temp.replace(wrapper)
    report = {'source': str(source), 'source_bytes': initial.st_size,
              'source_sha256': before.hexdigest(), 'scheduled': str(target),
              'scheduled_sha256': after.hexdigest(), 'combined': str(wrapper),
              'original_combined': original.decode(), 'original_combined_sha256': hashlib.sha256(original).hexdigest(),
              'combined_sha256': hashlib.sha256(wrapper_bytes).hexdigest(),
              'rules': selected, 'pool': 'highmem_pool', 'depth': 2,
              'global_jobs': int(os.environ.get('PBAM00_BUILD_JOBS', os.cpu_count())),
              'commands_and_dependencies_unchanged': True,
              'shards_copied': False, 'phone_operations': False}
    (out / 'pbam00-host-memory.json').write_text(json.dumps(report, indent=2) + '\n')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
