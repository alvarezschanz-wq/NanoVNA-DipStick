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

BAT3_MARKERS = tuple(m.replace(b"V0.4.0-RC4", b"V0.4-BAT3") for m in TDR_MARKERS)

BAT4_MARKERS = tuple(m.replace(b"V0.4.0-RC4", b"V0.4-BAT4") for m in TDR_MARKERS)

RELEASE_MARKERS = (
    b"RF Toolbox V0.4.0\0",
    *(m for m in TDR_MARKERS if b"V0.4.0-RC4" not in m),
    b"BAT RAW ", b" x11.1 ", b"PA15 KEEP", b"RF restart failed",
)

RELEASE_FORBIDDEN_MARKERS = (b"Enjoying DipStick? Scan to say thanks:",
                             b"Buy me a coffee", b"YouTube: Dude Tested")

def validate(data, toolbox=False, tdr=False, rc5=False, bat3=False, bat4=False, release=False):
    n = len(data)
    if not 8 <= n <= MAX_SIZE:
        raise ValueError(f'BIN has {n} bytes; stock F1 bootloader maximum is {MAX_SIZE} bytes')
    sp, reset = struct.unpack_from('<II', data)
    if sp != 0x20010000:
        raise ValueError(f'Unexpected initial MSP 0x{sp:08x}')
    if not (reset & 1 and BASE <= (reset & ~1) < BASE + n):
        raise ValueError(f'Invalid reset vector 0x{reset:08x} for F1 application')
    if toolbox or tdr or rc5 or bat3 or bat4 or release:
        for marker in (RELEASE_MARKERS if release else BAT4_MARKERS if bat4 else
                       BAT3_MARKERS if bat3 else RC5_MARKERS if rc5 else
                       TDR_MARKERS if tdr else MARKERS):
            if marker not in data:
                raise ValueError(f'Missing expected marker: {marker.decode()}')
    if release:
        for marker in RELEASE_FORBIDDEN_MARKERS:
            if marker in data:
                raise ValueError(f"Unexpected promotional About marker: {marker.decode()}")
    return n

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('image', type=pathlib.Path)
    parser.add_argument('--toolbox', action='store_true')
    parser.add_argument('--tdr', action='store_true')
    identity = parser.add_mutually_exclusive_group()
    identity.add_argument('--rc5', action='store_true')
    identity.add_argument('--bat3', action='store_true')
    identity.add_argument('--bat4', action='store_true')
    identity.add_argument('--release', action='store_true',
                          help='Require exact v0.4.0 identity, BAT4 diagnostics, RC5 restart marker and no promotional About labels')
    args = parser.parse_args()
    try:
        n = validate(args.image.read_bytes(), toolbox=args.toolbox, tdr=args.tdr,
                     rc5=args.rc5, bat3=args.bat3, bat4=args.bat4, release=args.release)
    except (OSError, ValueError) as e:
        parser.exit(1, f'FAIL: {e}\n')
    print(f'PASS F1 image: {n} bytes; {MAX_SIZE-n} bytes below documented bootloader limit')

if __name__ == '__main__':
    main()
