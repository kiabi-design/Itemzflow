#!/usr/bin/env python3
"""
Create param.sfo for PS4 homebrew PKG
Compatible with PS4 firmware 5.00+ (covers 5.05, 6.72, 7.02, 7.55, 9.00, etc.)

NOTE: PkgTool.Core (LibOrbisPkg) only supports UTF-8 string type (0x0004).
Integer types (0x0200) cause "Unknown SFO type: 0200" error.
All values must be stored as strings.
"""

import struct

# param.sfo format (PSF - PlayStation Format)
# Header: magic(4) + version(4) + key_table_offset(4) + data_table_offset(4) + entry_count(4)
# Index entries: key_offset(2) + format(2) + data_len(4) + data_max_len(4) + data_offset(4)
# Format: 0x0004 = UTF-8 string (null-terminated, 4-byte aligned)

def make_param_sfo():
    # Keys and values - ALL as strings (PkgTool.Core doesn't support int32 type 0x0200)
    params = {
        'TITLE_ID': 'ITEM00001',
        'TITLE': 'Itemzflow Game Manager',
        'VERSION': '01.08',
        'APP_VER': '01.09',
        'CONTENT_ID': 'IV0002-ITEM00001_00-STOREUPD00000000',
        'SYSTEM_VER': '5.00',        # Min firmware 5.00 (compatible with 5.05, 6.72, 7.02, 7.55, 9.00, 11.00, 13.52+)
        'CATEGORY': 'gd',            # Game Data
        'FORMAT': 'obs',             # Official format
        'APP_TYPE': '1',             # 1 = Game (as string)
        'PARENTAL_LEVEL': '1',       # Level 1 (as string)
        'ATTRIBUTE': '0',            # As string
        'DOWNLOAD_DATA_SIZE': '0',   # As string
    }

    # Build key table (null-terminated strings)
    key_table = b''
    key_offsets = {}
    for key in params:
        key_offsets[key] = len(key_table)
        key_table += key.encode('utf-8') + b'\x00'

    # Align key table to 4 bytes
    key_table_padding = (4 - (len(key_table) % 4)) % 4
    key_table += b'\x00' * key_table_padding

    # Build data table and index entries - ALL as UTF-8 strings (format 0x0004)
    data_table = b''
    index_entries = b''
    data_offset = 0
    format_code = 0x0004  # UTF-8 string only

    for key in params:
        value = params[key]
        key_off = key_offsets[key]

        # Store as UTF-8 string with null terminator
        data = value.encode('utf-8') + b'\x00'
        data_padding = (4 - (len(data) % 4)) % 4
        data += b'\x00' * data_padding

        data_len = len(data)
        data_max_len = data_len

        # Index entry: key_offset(2) + format(2) + data_len(4) + data_max_len(4) + data_offset(4)
        index_entries += struct.pack('<HHIII', key_off, format_code, data_len, data_max_len, data_offset)

        data_table += data
        data_offset += len(data)

    # Align data table
    data_padding = (4 - (len(data_table) % 4)) % 4
    data_table += b'\x00' * data_padding

    # Header
    magic = b'\x00PSF'
    version = struct.pack('<I', 1)  # Version 1.1
    key_table_offset = struct.pack('<I', 20 + len(index_entries))
    data_table_offset = struct.pack('<I', 20 + len(index_entries) + len(key_table))
    entry_count = struct.pack('<I', len(params))

    header = magic + version + key_table_offset + data_table_offset + entry_count

    return header + index_entries + key_table + data_table

if __name__ == '__main__':
    sfo_data = make_param_sfo()
    with open('/home/user/Itemzflow-PS5-Fork/App-Media-Assets/sce_sys/param_fork.sfo', 'wb') as f:
        f.write(sfo_data)
    print(f'Created param_fork.sfo ({len(sfo_data)} bytes)')
    print('SYSTEM_VER = 5.00')
    print('All values stored as UTF-8 strings (type 0x0004)')