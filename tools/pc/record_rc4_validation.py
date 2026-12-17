#!/usr/bin/env python3
"""Record exact RC4 hardware-tested image; no flashing, git or network actions."""
import argparse, datetime, hashlib, pathlib, re, subprocess, sys, tempfile
ROOT = pathlib.Path(__file__).resolve().parents[2]
MANIFEST = ROOT / 'verification/publication-files.sha256'
RECORD = ROOT / 'verification/rc04/final-image.md'
BUILD = ROOT / 'NANOVNA_F/build'
ELF = BUILD / 'NanoVNA-F_DipStick-V0.4.0-RC4.elf'
BIN = BUILD / 'flash-rc4/update.bin'
def run(*args):
    return subprocess.check_output(args, text=True).strip()
def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--hardware-pass', action='store_true', required=True, help='Attest exact BIN installed and full physical checklist passed (see RC4-PUBLICATION.md)')
    p.add_argument('--notes', default='', help='Document unavailable optional checks or observations; do not attest tests that were not run.')
    args = p.parse_args()
    subprocess.run(['sha256sum','--quiet','-c',str(MANIFEST)],cwd=ROOT,check=True)
    subprocess.run([sys.executable,str(ROOT/'tools/pc/check_f1_image.py'),str(BIN),'--tdr'],check=True)
    data=BIN.read_bytes(); digest=hashlib.sha256(data).hexdigest()
    if (BIN.parent/'SHA256SUMS.txt').read_text().strip()!=digest+'  update.bin':
        raise SystemExit('Image differs from staged checksum.')
    with tempfile.TemporaryDirectory() as d:
        out=pathlib.Path(d)/'from-elf.bin'
        subprocess.run(['arm-none-eabi-objcopy','-O','binary',str(ELF),str(out)],check=True)
        if out.read_bytes()!=data: raise SystemExit('ELF and update.bin differ.')
    nm=run('arm-none-eabi-nm','-n',str(ELF))
    syms={m[1]:int(m[0],16) for m in re.findall(r'^([0-9a-fA-F]+)\s+\S\s+(_ebss|_estack)$',nm,re.M)}
    stack=syms['_estack']-syms['_ebss']; flash=163840-len(data)
    if syms['_estack']!=0x20010000 or not 0x20000000<=syms['_ebss']<=0x20010000 or stack<6144 or flash<0:
        raise SystemExit('Memory gate failed.')
    size=run('arm-none-eabi-size',str(ELF)).splitlines()[-1].split()
    cc=run('arm-none-eabi-gcc','--version').splitlines()[0]
    RECORD.write_text(f'''# RC4 final image\n\nMaintainer (LU1WBA) attests installation and applicable physical checklist PASS for the exact image below on {datetime.date.today().isoformat()}. Functional confirmation only.\n\n- Image: `update.bin` — {len(data)} bytes\n- SHA256: `{digest}`\n- Toolchain: `{cc}`\n- ELF text/data/bss: {size[0]}/{size[1]}/{size[2]} bytes\n- Flash headroom: {flash} bytes (limit 163840)\n- `_ebss=0x{syms['_ebss']:08x}`, `_estack=0x{syms['_estack']:08x}`\n- Stack space: {stack} bytes; {stack-6144} above linker minimum. Actual maximum stack usage not measured.\n- Structural F1 image check, staged checksum and ELF/BIN byte comparison: PASS.\n- Hardware checklist: identity, calibration persistence, S11, S21, Filter Check, PC Link, TDR full/PEAK/ZOOM/BACK, SOL cancellation, Tune coverage, global units, Coax Test, all themes and transitions: maintainer-reported PASS.\n''')
    if args.notes:
        with RECORD.open('a') as f: f.write('\nMaintainer notes (including any unavailable optional checks): ' + args.notes + '\n')
    paths=[line[66:] for line in MANIFEST.read_text().splitlines() if line]
    MANIFEST.write_text(''.join(f'{hashlib.sha256((ROOT/x).read_bytes()).hexdigest()}  {x}\n' for x in paths))
    subprocess.run(['sha256sum','--quiet','-c',str(MANIFEST)],cwd=ROOT,check=True)
    print(f'PASS RC4: {len(data)} bytes, {flash} Flash free, stack {stack}; SHA256 {digest}')
    if flash<512: print('WARNING: below desired 512-byte Flash headroom; review before publishing.')
if __name__=='__main__': main()
