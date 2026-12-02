# SPDX-License-Identifier: Apache-2.0
"""Read DT_NEEDED from 32/64-bit ELF program headers without host tools."""
import struct


def needed(path):
    data = path.read_bytes()
    if data[:6] not in (b'\x7fELF\x01\x01', b'\x7fELF\x02\x01'):
        raise ValueError(f'Not a little-endian ELF: {path}')
    wide = data[4] == 2
    offset = struct.unpack_from('<Q' if wide else '<I', data, 32 if wide else 28)[0]
    stride, count = struct.unpack_from('<HH', data, 54 if wide else 42)
    loads, dynamic = [], None
    for index in range(count):
        at = offset + index * stride
        row = struct.unpack_from('<IIQQQQQQ' if wide else '<IIIIIIII', data, at)
        kind = row[0]
        fileoff, vaddr, length = (row[2], row[3], row[5]) if wide else (row[1], row[2], row[4])
        if kind == 1:
            loads.append((vaddr, fileoff, length))
        if kind == 2:
            dynamic = (fileoff, length)
    if dynamic is None:
        return []
    tags, strtab, strsz = [], None, None
    size, fmt = (16, '<qQ') if wide else (8, '<iI')
    for at in range(dynamic[0], sum(dynamic), size):
        tag, value = struct.unpack_from(fmt, data, at)
        if tag == 0:
            break
        if tag == 1:
            tags.append(value)
        elif tag == 5:
            strtab = value
        elif tag == 10:
            strsz = value
    if not tags:
        return []
    if strtab is None or strsz is None:
        raise ValueError(f'ELF lacks dynamic string table: {path}')
    mapped = [off + strtab - start for start, off, length in loads
              if start <= strtab and strtab + strsz <= start + length]
    if len(mapped) != 1:
        raise ValueError(f'ELF string table mapping ambiguous: {path}')
    table = data[mapped[0]:mapped[0] + strsz]
    names = []
    for index in tags:
        end = table.find(b'\0', index)
        if index >= len(table) or end < 0:
            raise ValueError(f'Invalid ELF string index: {path}')
        names.append(table[index:end].decode('ascii'))
    return sorted(set(names))
