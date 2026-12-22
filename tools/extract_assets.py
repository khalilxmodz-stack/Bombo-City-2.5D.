#!/usr/bin/env python3
"""Extract the four original WebP atlases embedded in KIX CITY's HTML file."""
from __future__ import annotations

import argparse
import base64
import re
import sys
from io import BytesIO
from pathlib import Path

try:
    from PIL import Image
except ImportError:
    print("Pillow is required: python3 -m pip install Pillow", file=sys.stderr)
    raise SystemExit(2)

ATLAS_NAMES = {
    "SPRITE_DATA": "sprites.png",
    "TEXTURE_DATA": "ground.png",
    "EXTRA_DATA": "extra.png",
    "WALK_DATA": "walk.png",
}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("html", type=Path, help="Original KIX CITY 0.8 HTML file")
    parser.add_argument("--output", type=Path, default=Path("assets/atlases"))
    args = parser.parse_args()

    try:
        source = args.html.read_text(encoding="utf-8")
    except OSError as exc:
        print(f"Cannot read source HTML: {exc}", file=sys.stderr)
        return 1

    args.output.mkdir(parents=True, exist_ok=True)
    for variable, filename in ATLAS_NAMES.items():
        match = re.search(rf"const\s+{variable}\s*=\s*['\"]([^'\"]+)['\"]", source)
        if not match:
            print(f"Missing embedded atlas variable: {variable}", file=sys.stderr)
            return 1
        try:
            payload = base64.b64decode(match.group(1), validate=True)
            with Image.open(BytesIO(payload)) as image:
                image = image.convert("RGBA")
                factor = 2 if variable in ("EXTRA_DATA", "TEXTURE_DATA") else 4
                image = image.resize(
                    (image.width // factor, image.height // factor),
                    Image.Resampling.NEAREST,
                )
                image = image.quantize(
                    colors=32,
                    method=Image.Quantize.FASTOCTREE,
                    dither=Image.Dither.NONE,
                )
                image.save(args.output / filename, format="PNG", optimize=True)
        except Exception as exc:
            print(f"Could not decode {variable}: {exc}", file=sys.stderr)
            return 1
        print(f"Extracted {args.output / filename}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
