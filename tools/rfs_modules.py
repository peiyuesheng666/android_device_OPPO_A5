#!/usr/bin/env python3
"""Resolve existing platform RFS links without modifying their definitions."""
import re

def resolve_rfs_modules(blueprint, settings):
    result = {}
    text = blueprint.read_text(encoding='utf-8')
    for block in re.findall(r'install_symlink \{\n.*?^\}', text, re.M | re.S):
        name = re.search(r'name:\s*"([^"]+)"', block).group(1)
        path = re.search(r'installed_location:\s*"([^"]+)"', block).group(1)
        expression = block.split('symlink_target:', 1)[1]
        if expression.lstrip().startswith('"'):
            target = re.search(r'"([^"]+)"', expression).group(1)
        else:
            variable = re.search(r'soong_config_variable\("rfs",\s*"([^"]+)"\)', expression)
            if variable is None:
                raise ValueError('Unsupported platform RFS expression: ' + path)
            options = {a or b: c for a, b, c in
                       re.findall(r'(?:"([^"]+)"|(default)):\s*"([^"]+)"', expression)}
            target = options.get(settings.get(variable.group(1)), options.get('default'))
        if path in result or not target:
            raise ValueError('Duplicate or unresolved platform RFS path: ' + path)
        result[path] = {'module': name, 'target': target}
    return result

RFS_SETTINGS = {
    'persist_symlink_target': 'default',
    'firmware_symlink_target': 'firmware',
    'mpss_firmware_symlink_target': 'firmware',
}


def effective_rfs_target(original):
    """Retain original inode evidence; use the actual mounted persist path."""
    if original.startswith('/persist/'):
        return '/mnt/vendor/persist/' + original[len('/persist/'):]
    return original
