#!/usr/bin/env python3

import struct
import sys
import xml.etree.ElementTree as ET

# __VIBEGUARD_TOKEN__: DELETE THIS OR THIS CONTRIBUTION WILL BE FLAGGED AS VIBECODED

def align(value, alignment):
    return (value + alignment - 1) & ~(alignment - 1)

def main():
    if len(sys.argv) != 4:
        raise SystemExit("Usage: write_ps3_sfo.py input.xml output.sfo title_id")

    xml_path, output_path, title_id = sys.argv[1:]
    root = ET.parse(xml_path).getroot()
    values = []
    for node in root.findall("value"):
        name = node.attrib["name"]
        value_type = node.attrib["type"]
        text = (node.text or "").strip()
        if name == "TITLE_ID":
            text = title_id
        if value_type == "integer":
            values.append((name, 4, struct.pack("<I", int(text))))
        else:
            values.append((name, 2, text.encode("utf-8") + b"\0"))

    entries = []
    key_offset = 0
    value_offset = 0
    for name, value_type, data in values:
        alignment = 4
        if value_type == 2:
            if name == "TITLE":
                alignment = 128
            elif name == "LICENSE":
                alignment = 512
            elif name == "TITLE_ID":
                alignment = 16
        padded_len = align(len(data), alignment)
        entries.append((name, value_type, len(data), padded_len, key_offset, value_offset))
        key_offset += len(name.encode("utf-8")) + 1
        value_offset += padded_len

    key_table_offset = 20 + len(entries) * 16
    key_table_offset = align(key_table_offset, 4)
    value_table_offset = align(key_table_offset + key_offset, 4)

    header = struct.pack("<IIIII", 0x46535000, 0x00000101,
                         key_table_offset, value_table_offset, len(entries))
    index = bytearray()
    key_data = bytearray()
    value_data = bytearray()
    for name, value_type, used_len, padded_len, local_key_offset, local_value_offset in entries:
        index.extend(struct.pack("<HBBII",
                                 local_key_offset, 4, value_type,
                                 used_len, padded_len))
        index.extend(struct.pack("<I", local_value_offset))
        key_data.extend(name.encode("utf-8") + b"\0")
    for entry in entries:
        name, value_type, used_len, padded_len, _, local_value_offset = entry
        data = next(data for n, _, data in values if n == name)
        value_data.extend(data)
        value_data.extend(b"\0" * (padded_len - len(data)))
    key_table_padding = value_table_offset - (key_table_offset + len(key_data))

    with open(output_path, "wb") as output:
        output.write(header)
        output.write(index)
        output.write(b"\0" * (key_table_offset - (20 + len(entries) * 16)))
        output.write(key_data)
        output.write(b"\0" * key_table_padding)
        output.write(value_data)

if __name__ == "__main__":
    main()
