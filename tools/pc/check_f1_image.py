#!/usr/bin/env python3
"""Check F1 application image for the documented stock bootloader. No device I/O."""
import argparse
import pathlib
import struct

BASE = 0x08010000
MAX_SIZE = 0x28000
MARKERS = (b'RF Toolbox V0.4-RFa2d', b'Filter Check', b'Filter type', b'V0.4-RFa2d')

TDR_MARKERS = (b"RF Toolbox V0.4.0-RC4", b"Filter Check", b"Filter type", b"V0.4.0-RC4", b"TDR Analyzer", b"TDR OVERVIEW", b"TDR DETAIL", b"TDR ULTRA", b"TDR ZOOM", b"Independent build", b"RF Toolbox by LU1WBA")

RC5_MARKERS = tuple(m.replace(b"RC4", b"RC5") for m in TDR_MARKERS)

def validate(data, toolbox=False, tdr=False, rc5=False):
    n = len(data)
    if not 8 <= n <= MAX_SIZE:
        raise ValueError(f'BIN has {n} bytes; stock F1 bootloader maximum is {MAX_SIZE} bytes')
    sp, reset = struct.unpack_from('<II', data)
    if sp != 0x20010000:
        raise ValueError(f'Unexpected initial MSP 0x{sp:08x}')
    if not (reset & 1 and BASE <= (reset & ~1) < BASE + n):
        raise ValueError(f'Invalid reset vector 0x{reset:08x} for F1 application')
    if toolbox or tdr or rc5:
        for marker in (RC5_MARKERS if rc5 else TDR_MARKERS if tdr else MARKERS):
            if marker not in data:
                raise ValueError(f'Missing expected marker: {marker.decode()}')
    return n

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('image', type=pathlib.Path)
    parser.add_argument('--toolbox', action='store_true')
    parser.add_argument('--tdr', action='store_true')
    parser.add_argument('--rc5', action='store_true', help='Require exact RC5 identity and toolbox features')
    args = parser.parse_args()
    try:
        n = validate(args.image.read_bytes(), args.toolbox, args.tdr, args.rc5)
    except (OSError, ValueError) as e:
        parser.exit(1, f'FAIL: {e}\n')
    print(f'PASS F1 image: {n} bytes; {MAX_SIZE-n} bytes below documented bootloader limit')

if __name__ == '__main__':
    main()
