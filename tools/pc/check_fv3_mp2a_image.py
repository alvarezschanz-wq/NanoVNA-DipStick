#!/usr/bin/env python3
"""Structural check for the MP2a F3 application only. Not hardware certification."""
import argparse
from pathlib import Path
import struct

BASE = 0x08010000
SETTINGS = 0x0803C000
MAX_SIZE = SETTINGS - BASE
STACK = 0x20018000
MARKERS = (b"F3 V0.3-MP2a - experimental S11", b"V0.3-MP2a",
           b"Synthesizers: LMX type", b"Synthesizers: MAX type")

def validate(data):
    n = len(data)
    if not 8 <= n <= MAX_SIZE or n % 4:
        raise ValueError(f"bad size/alignment: {n}; allowed at most {MAX_SIZE} bytes")
    sp, reset = struct.unpack_from("<II", data)
    if sp != STACK:
        raise ValueError(f"unexpected MSP: 0x{sp:08x}")
    if not reset & 1 or not BASE <= (reset & ~1) < BASE+n:
        raise ValueError(f"reset vector outside F3 image: 0x{reset:08x}")
    for marker in MARKERS:
        if marker not in data:
            raise ValueError(f"missing F3 MP2a marker: {marker.decode()}")
    return n

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("image", type=Path)
    args = parser.parse_args()
    try:
        n = validate(args.image.read_bytes())
    except (OSError, ValueError) as exc:
        parser.exit(1, f"FAIL: {exc}\n")
    print(f"PASS F3 MP2a image: {n} bytes; {MAX_SIZE-n} bytes before settings region")

if __name__ == "__main__":
    main()
