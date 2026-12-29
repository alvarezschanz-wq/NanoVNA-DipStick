# BAT4 experimental image record

- Published RC4 base: commit 1f1ccd2c96ab7e30c9fa7a875a80a8f32fa4f283.
- Firmware: RF Toolbox V0.4-BAT4, original NanoVNA-F v1 (STM32F103VE).
- Maintainer LU1WBA reports that the locally installed BAT4 worked very well; the supplied binary is the exact image intended for external testing of issue #2.
- This is not a general HW3.1 compatibility confirmation. No detailed new physical RF checklist has been supplied; the automated RF regressions passed on the native simulator.
- ARM ELF size reported by maintainer: text 160776, data 140, bss 58544, decimal total 219460.
- Exact update.bin size: 160916 bytes. Maximum 163840; margin 2924 bytes.
- _ebss = 0x2000e540; _estack = 0x20010000; static stack reservation 6848 bytes (minimum 6144, margin 704). This is not a measurement of peak stack usage.
- SHA-256 independently verified against the supplied checksum: 540da388afcacfa472a8cf14601543d00b29ea6d0bc47b047a65be743b57182e.
- BAT4 structural image checker: PASS; vector table, size and firmware identification markers verified.
- Native GCC/UBSan: 1722 synthetic conversion cases, EMA and register-mock tests; simulated 30 mV p-p input reduced to 7 mV p-p, percentage transitions 72 to 1 in the tested sequence. Font, TDR, Filter Check, S21, USB and navigation tests pass; five themes and -Oz/TDR-disabled navigation checked. Simulation is not physical electrical validation.

The hardware divider and PA15 behavior of the reporter's HW3.1 device remain to be tested. No bootloader or Flash layout changes. This branch is independent of the RC4 release.

## Subsequent standalone BAT4 reports

- abochkoff, HW3.1 / bootloader 1.1.0: battery indicator 94–96% without USB, 100% while charging, three keys work. [Report](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues/2#issuecomment-7872881190).
- Flying-Pit (DG3VG), HW3.1 / bootloader 0.0.5: battery indicator working, all three buttons work, gradual increase during charging; About BAT RAW 3952mV x11.1 PA15 KEEP, PC0 356mV VDDA 3300mV ADC 441 REF 1490. [Report](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues/3#issuecomment-7876585807).

These reports confirm the BAT4 battery behaviour on the tested devices, not general compatibility or combined v0.4.0 RF validation.
