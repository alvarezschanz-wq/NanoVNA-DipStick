# RC3 final image

Maintainer (LU1WBA) attests installation and full physical checklist PASS for the exact image below on 2026-12-17. Functional confirmation only.

- Image: `update.bin` — 163148 bytes
- SHA256: `746d8c3c6a613afc854982ddb74a3f34f96ee8305c636d9af556a99640230bf5`
- Toolchain: `arm-none-eabi-gcc (15:14.2.rel1-1) 14.2.1 20241119`
- ELF text/data/bss: 163008/140/58464 bytes
- Flash headroom: 692 bytes (limit 163840)
- `_ebss=0x2000e4f0`, `_estack=0x20010000`
- Stack space: 6928 bytes; 784 above linker minimum. Actual maximum stack usage not measured.
- Structural F1 image check, staged checksum and ELF/BIN byte comparison: PASS.
- Hardware checklist: identity, calibration persistence, S11, S21, Filter Check, PC Link, TDR full/PEAK/ZOOM/BACK and transitions: maintainer-reported PASS.
