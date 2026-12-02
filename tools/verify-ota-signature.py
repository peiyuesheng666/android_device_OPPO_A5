#!/usr/bin/env python3
"""Verify Android whole-file OTA CMS signature and expected build certificate."""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('package', type=Path)
p.add_argument('--certificate', type=Path, required=True)
p.add_argument('--report', type=Path, required=True)
a = p.parse_args()
size = a.package.stat().st_size
with a.package.open('rb') as src:
    src.seek(-6, 2)
    start, marker, comment = struct.unpack('<3H', src.read(6))
    assert marker == 0xffff and 6 < start <= comment
    assert comment + 22 <= size
    src.seek(-comment - 22, 2)
    eocd = src.read(comment + 22)
    assert eocd[:4] == b'PK\x05\x06'
    assert b'PK\x05\x06' not in eocd[4:], 'Duplicate EOCD signature'
    assert struct.unpack_from('<H', eocd, 20)[0] == comment
    signature = eocd[-start:-6]
    signed_size = size - comment - 2
    with tempfile.TemporaryDirectory(prefix='a5-ota-signature-') as td:
        tmp = Path(td)
        sigfile, signer = tmp / 'signature.der', tmp / 'signer.pem'
        sigfile.write_bytes(signature)
        proc = subprocess.Popen(['openssl', 'cms', '-verify', '-inform', 'DER', '-binary',
                                 '-in', str(sigfile), '-content', '/dev/stdin', '-noverify',
                                 '-out', '/dev/null', '-signer', str(signer)],
                                stdin=subprocess.PIPE, stdout=subprocess.DEVNULL,
                                stderr=subprocess.PIPE)
        src.seek(0)
        remaining = signed_size
        try:
            while remaining:
                chunk = src.read(min(1024 * 1024, remaining))
                assert chunk
                proc.stdin.write(chunk)
                remaining -= len(chunk)
            proc.stdin.close()
            stderr = proc.stderr.read().decode(errors='replace')
            assert proc.wait() == 0, stderr
        finally:
            if proc.poll() is None:
                proc.terminate()
                proc.wait()
        actual = subprocess.check_output(['openssl', 'x509', '-in', str(signer), '-outform', 'DER'])
        expected = subprocess.check_output(['openssl', 'x509', '-in', str(a.certificate), '-outform', 'DER'])
        assert actual == expected, 'Unexpected OTA signing certificate'
record = {'status': 'WHOLE_FILE_SIGNATURE_PASSED', 'package': str(a.package.resolve()),
          'signed_bytes': signed_size, 'certificate_sha256': hashlib.sha256(actual).hexdigest(),
          'expected_certificate': str(a.certificate.resolve()),
          'scope': 'Cryptographic whole-file signature verified against the explicit local build certificate; does not prove trust by the installed Recovery or runtime compatibility.'}
a.report.write_text(json.dumps(record, indent=2) + '\n')
print(json.dumps(record, indent=2))
