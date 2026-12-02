#!/usr/bin/env python3
"""Bind unchanged A5 partitions to a completed full build before OTA export."""
import hashlib
import json
from pathlib import Path
import re


def require(value, message):
    if not value:
        raise ValueError(message)


def sha(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for data in iter(lambda: stream.read(8 * 1024 * 1024), b''):
            digest.update(data)
    return digest.hexdigest()


def verify(directory, android_root, out_dir='out'):
    directory, android_root = Path(directory).resolve(), Path(android_root).resolve()
    match = re.fullmatch(r'\d{8}-(shared\d+)', directory.name)
    require(match is not None, 'Expected exact formal shared build run')
    require((directory / 'phase').read_text().strip() ==
            'formal_build_complete_c17_preflight_pending', 'Full build has not completed before C17 gate')
    origin_path = directory / 'build-origin.json'
    origin = json.loads(origin_path.read_text(encoding='utf-8-sig'))
    require(origin.get('schema_version') == 1 and origin.get('observed_live_process') is True and
            origin.get('formal_run') == str(directory) and origin.get('android_root') == str(android_root) and
            origin.get('out_dir') == out_dir and origin.get('full_build_target') == 'otapackage',
            'Checkout/output is not bound to the observed full-build process')
    process, full = origin['build_process'], origin['full_build_process']
    require(process['pid'] == int((directory / 'build.pid').read_text()) and
            origin['supervisor_process']['pid'] == int((directory / 'supervisor.pid').read_text()) and
            process['cwd'] == full['cwd'] == str(android_root) and
            process['argv'] == ['bash', './device/oppo/PBAM00/tools/build-rom.sh'] and
            process['start_ticks'] > 0 and full['start_ticks'] > 0 and
            full['argv'][0] == str(android_root / out_dir / 'soong_ui') and
            '--all-modules' in full['argv'] and '--dir=' + str(android_root) in full['argv'] and
            full['argv'][-1] == 'otapackage', 'Original full-build process/target binding differs')
    recipe = android_root / 'device/oppo/PBAM00/tools/build-rom.sh'
    require(origin.get('recipe') == str(recipe) and sha(recipe) == origin.get('recipe_sha256') and
            (android_root / out_dir).stat().st_ino == origin.get('out_inode'),
            'Full-build recipe or retained output directory changed')
    suffix = match.group(1)
    result_path = directory / ('build-result-' + suffix + '.json')
    exit_path = directory / ('build-' + suffix + '.exit')
    log = directory / ('build-' + suffix + '.log')
    result = json.loads(result_path.read_text(encoding='utf-8-sig'))
    require(result.get('exit') == 0 and exit_path.read_text().strip() == '0',
            'Formal full build did not exit zero')
    require(log.stat().st_size == result.get('log_bytes') and sha(log) == result.get('log_sha256'),
            'Formal full build raw log changed or is incomplete')
    # Preserve/hash the raw log; parse only a view with ANSI UI escapes removed.
    # The real full-build success line is colored even in redirected logs.
    text = re.sub(r'\x1b\[[0-?]*[ -/]*[@-~]', '', log.read_text(errors='replace'))
    for key, value in (('TARGET_PRODUCT', 'custom_PBAM00'), ('TARGET_BUILD_VARIANT', 'userdebug'),
                       ('OUT_DIR', out_dir)):
        require(set(re.findall(r'^' + key + r'=(.*)$', text, re.M)) == {value},
                'Full-build log product/configuration differs: ' + key)
    require(re.search(r'#### build completed successfully[^\n]*####\s+RESTORED_FULL_COMBINED_GRAPH\s*\Z', text),
            'Missing completed full-build/graph-restoration terminal markers')
    product = (android_root / out_dir / 'target/product/PBAM00').resolve()
    require(product.is_relative_to(android_root), 'Product output escapes Android checkout')
    require((product / 'previous_build_config.mk').read_text().strip() ==
            'PREVIOUS_BUILD_CONFIG := custom_PBAM00-userdebug', 'Formal output is not A5 userdebug')
    target = product / 'obj/PACKAGING/target_files_intermediates/custom_PBAM00-target_files/IMAGES'
    components = {}
    for name in ('boot.img', 'vendor.img'):
        target_file = target / name
        # Native otapackage creates vendor directly in target-files. It does
        # not require a second installed product/vendor.img. Preserve the
        # mandatory independent product boot comparison and reject any
        # conflicting installed vendor copy if one exists.
        product_file = product / name
        source = target_file if name == 'vendor.img' else product_file
        digest = sha(source)
        require(source.stat().st_size > 0 and digest == sha(target_file),
                'Full-build product and target-files differ: ' + name)
        counterpart = {'path': str(product_file), 'present': product_file.exists()}
        if product_file.exists():
            counterpart['bytes'] = product_file.stat().st_size
            counterpart['sha256'] = sha(product_file)
            require(counterpart['bytes'] == source.stat().st_size and counterpart['sha256'] == digest,
                    'Installed product copy differs from canonical target-files: ' + name)
        components[name] = {'source': str(source), 'bytes': source.stat().st_size,
                            'sha256': digest, 'target_files_source': str(target_file),
                            'target_files_sha256': digest,
                            'source_kind': 'target_files' if name == 'vendor.img' else 'product_matches_target_files',
                            'product_counterpart': counterpart}
    return {'mode': 'formal_full_build_before_ota', 'formal_run': str(directory),
            'android_root': str(android_root), 'out_dir': out_dir,
            'build_origin': str(origin_path), 'build_origin_sha256': sha(origin_path),
            'build_result': str(result_path), 'build_result_sha256': sha(result_path),
            'build_exit': str(exit_path), 'build_exit_sha256': sha(exit_path),
            'build_log': str(log), 'build_log_bytes': log.stat().st_size,
            'build_log_sha256': result['log_sha256'], 'components': components,
            'image_mutations': False, 'OTA_packaging_required': False}
