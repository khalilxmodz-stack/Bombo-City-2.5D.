#!/usr/bin/env python3
"""Pack atlas PNGs in a compact 64-colour ZIP and split it into base64 text chunks."""
from __future__ import annotations
import argparse
import base64
import io
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile
from PIL import Image

def main() -> int:
    parser=argparse.ArgumentParser()
    parser.add_argument("atlas_dir",type=Path)
    parser.add_argument("output_dir",type=Path)
    parser.add_argument("--chunk-size",type=int,default=100000)
    args=parser.parse_args()
    names=("sprites.png","ground.png","extra.png","walk.png")
    args.output_dir.mkdir(parents=True,exist_ok=True)
    archive=args.output_dir.parent/"original-atlases.zip"
    with ZipFile(archive,"w",compression=ZIP_DEFLATED,compresslevel=9) as z:
        for name in names:
            path=args.atlas_dir/name
            if not path.is_file(): raise SystemExit(f"missing atlas: {path}")
            with Image.open(path) as src:
                reduced=src.convert("RGBA").quantize(colors=64,method=Image.Quantize.FASTOCTREE,dither=Image.Dither.NONE)
                buf=io.BytesIO()
                reduced.save(buf,format="PNG",optimize=True)
            z.writestr(f"atlases/{name}",buf.getvalue())
    encoded=base64.b64encode(archive.read_bytes()).decode("ascii")
    for old in args.output_dir.glob("part*"): old.unlink()
    for index,start in enumerate(range(0,len(encoded),args.chunk_size)):
        (args.output_dir/f"part{index:03d}").write_text(encoded[start:start+args.chunk_size],encoding="ascii")
    print(f"packed {archive.stat().st_size} bytes into {len(list(args.output_dir.glob('part*')))} chunks")
    return 0

if __name__=="__main__":
    raise SystemExit(main())
