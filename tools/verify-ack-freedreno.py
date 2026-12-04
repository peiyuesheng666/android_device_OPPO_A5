#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
import argparse, json
from pathlib import Path
from ack_freedreno import validated_runtime
p=argparse.ArgumentParser()
p.add_argument('--arm64', required=True, type=Path)
p.add_argument('--arm', required=True, type=Path)
p.add_argument('--stamp', type=Path)
a=p.parse_args()
result={arch:validated_runtime(getattr(a,arch),arch)[0] for arch in ('arm64','arm')}
if a.stamp:
    a.stamp.parent.mkdir(parents=True, exist_ok=True)
    a.stamp.write_text(json.dumps(result,sort_keys=True)+'\n')
print('Verified A5 arm64 + arm Freedreno inputs')
