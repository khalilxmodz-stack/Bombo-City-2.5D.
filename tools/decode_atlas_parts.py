#!/usr/bin/env python3
"""Join numbered base64 texture parts into the original-atlases ZIP."""
from __future__ import annotations
import base64
import binascii
import sys
from pathlib import Path

def main() -> int:
    if len(sys.argv) != 3:
        print("usage: decode_atlas_parts.py PARTS_DIR OUTPUT_ZIP", file=sys.stderr)
        return 2
    parts_dir, output = Path(sys.argv[1]), Path(sys.argv[2])
    parts = sorted(p for p in parts_dir.glob("part*") if p.is_file())
    if not parts:
        print(f"No atlas archive parts found in {parts_dir}", file=sys.stderr)
        return 1
    encoded = "".join(p.read_text(encoding="ascii").strip() for p in parts)
    try:
        data = base64.b64decode(encoded, validate=True)
    except (binascii.Error, ValueError) as exc:
        print(f"Invalid atlas archive base64: {exc}", file=sys.stderr)
        return 1
    if not data.startswith(b"PK"):
        print("Decoded texture archive is not a ZIP file", file=sys.stderr)
        return 1
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(data)
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
