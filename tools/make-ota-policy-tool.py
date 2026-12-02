"""Create a disposable copy of the built OTA generator with A5 install policy."""
import hashlib
import json
from pathlib import Path
import sys
import zipfile

source, dest, evidence = map(Path, sys.argv[1:])
assert not dest.exists()
with zipfile.ZipFile(source) as z:
    main = z.read('__main__.py').decode()
    old = '    runpy._run_module_as_main("ota_from_target_files", alter_argv=False)'
    assert main.count(old) == 1
    injected = '''    import edify_generator
    import common
    assert not any(arg.startswith("--backup") for arg in sys.argv[1:])
    _a5_append = edify_generator.EdifyGenerator.AppendExtra
    _a5_skipped_cache = []
    def _a5_append_extra(self, extra):
      if extra.strip() == 'delete_recursive("/data/system/package_cache");':
        _a5_skipped_cache.append(extra)
        return
      return _a5_append(self, extra)
    edify_generator.EdifyGenerator.AppendExtra = _a5_append_extra
    runpy._run_module_as_main("ota_from_target_files", alter_argv=False)
    assert common.OPTIONS.backuptool is False
    assert len(_a5_skipped_cache) == 2, "Unexpected package-cache cleanup count"
    print("A5 install policy: omitted exactly two userdata package-cache deletions; addon backup disabled by default")'''
    main = main.replace(old, injected)
    prefix_size = min(info.header_offset for info in z.infolist())
    with source.open('rb') as src, dest.open('wb') as out:
        out.write(src.read(prefix_size))
    with zipfile.ZipFile(dest, 'a') as out:
        for info in z.infolist():
            out.writestr(info, main.encode() if info.filename == '__main__.py' else z.read(info))
dest.chmod(0o755)
record = {'source': str(source), 'source_sha256': hashlib.sha256(source.read_bytes()).hexdigest(),
          'temporary_tool': str(dest), 'temporary_sha256': hashlib.sha256(dest.read_bytes()).hexdigest(),
          'scope': 'Disposable embedded OTA generator copy; exact two package-cache deletion statements suppressed, backup option omitted. Original tool/source untouched; signing, VINTF, block-image generation unchanged.'}
evidence.write_text(json.dumps(record, indent=2) + '\n')
print(json.dumps(record, indent=2))
