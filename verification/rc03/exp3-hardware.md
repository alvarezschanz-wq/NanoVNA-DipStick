# Exp3 hardware validation — 2026-12-16

Maintainer-reported functional tests on original NanoVNA-F, ARM GCC 14.2.1. All nine complementary checks passed. Text 163040, data 140, bss 58464; BIN 163180 bytes; `_ebss=0x2000e4f0`, `_estack=0x20010000`.

RG-58 VF 0.66, 4.65 m + T with open branch + 1 m + 50 Ω load: observed ULTRA events around 4.58 and 5.56 m; second event attribution provisional. Changes in termination and removal of T tested. Zoom, repeated acquisition, peak locations and cross-tool regressions satisfactory according to maintainer.

The following are original exp3 photographs, not RC3 screenshots or traceable accuracy data. The simple 4.65 m cable was tested open, short and terminated in 50 Ω. Approximate end-event readings: open −8.6 dB at 4.608 m, short −9.5 dB at 4.653 m, load −22 dB at 4.595 m. Impulse magnitude is not point-frequency return loss; cannot uniquely identify fault type.

| Open | Short | 50 Ω load |
|:---:|:---:|:---:|
| ![Open](open.webp) | ![Short](short.webp) | ![Load](load.webp) |

Original T experiment: [view 1](tee-1.webp), [view 2](tee-2.webp), [view 3](tee-3.webp), [view 4](tee-4.webp).
