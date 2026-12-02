# SPDX-License-Identifier: Apache-2.0
"""Fixed-size reviewed blob path adaptations; never bypass canonical checks."""
def replace_bytes(blob, rules):
    for rule in rules:
        old, new = rule['old'].encode(), rule['new'].encode()
        if not old or len(old) != len(new) or blob.count(old) != rule['count']:
            raise ValueError('Unexpected original blob byte replacement input')
        blob = blob.replace(old, new)
    return blob

def verify_bytes(blob, rules):
    for rule in rules:
        old, new = rule['old'].encode(), rule['new'].encode()
        if old in blob or blob.count(new) != rule['count']:
            raise ValueError('Missing or unexpected fixed-size blob path adaptation')
