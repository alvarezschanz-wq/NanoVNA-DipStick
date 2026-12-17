# UX2 hardware result (maintainer report)

Leonardo (LU1WBA) reports all nine physical checks satisfactory. The supplied ARM build output is:

- ELF text/data/bss: 159300/140/58472 bytes.
- update.bin: 159440 bytes, 4400 bytes below the 163840-byte application limit.
- _ebss = 0x2000e4f8, _estack = 0x20010000: 6920 bytes available for stack, 776 above the 6144-byte minimum.
- Relative to UX1: +1444 Flash bytes, +8 bytes static RAM.

Functional validation is maintainer-reported; exact BIN hash and maximum measured stack usage not supplied. UX2 is the experimental baseline for UX3, not a published release.
