#!/usr/bin/env python3
"""Structural check for the MP3D F2 Rev.D application only. Not hardware certification."""
import argparse
from pathlib import Path
import struct

BASE = 0x08010000
SETTINGS = 0x08048000
MAX_SIZE = SETTINGS - BASE
STACK = 0x20018000
MARKERS = (b"V0.4-MP3D", b"NanoVNA-F V2 Rev.D", b"RF TOOLBOX",
           b"TDR Analyzer", b"Transmission S21", b"Filter Check", b"PC Link (USB)")

def validate(data):
    n = len(data)
    if not 8 <= n <= MAX_SIZE or n % 4:
        raise ValueError(f"bad size/alignment: {n}; allowed at most {MAX_SIZE} bytes")
    sp, reset = struct.unpack_from("<II", data)
    if sp != STACK:
        raise ValueError(f"unexpected MSP: 0x{sp:08x}")
    if not reset & 1 or not BASE <= (reset & ~1) < BASE+n:
        raise ValueError(f"reset vector outside F2D image: 0x{reset:08x}")
    if n < 37*4:
        raise ValueError("missing USB IRQ vector")
    irq, = struct.unpack_from("<I",data,36*4)
    if not irq & 1 or not BASE <= (irq & ~1) < BASE+n:
        raise ValueError("USB IRQ20 vector invalid")
    for marker in MARKERS:
        if marker not in data:
            raise ValueError(f"missing F2 Rev.D MP3D marker: {marker.decode()}")
    return n

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path)
    args = parser.parse_args()
    try:
        n = validate(args.image.read_bytes())
    except (OSError, ValueError) as exc:
        parser.exit(1, f"FAIL: {exc}\n")
    print(f"PASS F2 Rev.D MP3D image: {n} bytes; {MAX_SIZE-n} bytes before settings region")

if __name__ == "__main__":
    main()
