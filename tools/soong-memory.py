#!/usr/bin/env python3
"""Apply A5 host memory limits to a generated bootstrap invocation only."""
import os
from pathlib import Path

root = Path(os.environ.get('OUT_DIR', 'out')) / 'soong'
source = root / 'bootstrap.ninja'
target = root / 'bootstrap.pbam00-memory.ninja'
text = source.read_text()
needle = 'env -i ${env} "$$BUILDER"'
if text.count(needle) != 1:
    raise SystemExit('Review changed Soong bootstrap command before applying host limits')
replacement = ('env -i GOGC=' + os.environ.get('GOGC', '25') +
               ' GOMEMLIMIT=' + os.environ.get('GOMEMLIMIT', '14GiB') +
               ' GOMAXPROCS=' + os.environ.get('SOONG_BUILD_THREADS', '16') +
               ' ${env} "$$BUILDER"')
result = text.replace(needle, replacement)
if not target.exists() or target.read_text() != result:
    target.write_text(result)
print(target)
