# Validation and known limitations — v0.4.0

**v0.4.0 stable release:** merges RC5 and BAT4; both were individually hardware-tested. Integrated R01 native and ARM checks pass; LU1WBA confirmed all planned physical tests on 2026-12-30. R02 changes only F1 About rendering (no promotional QR codes) and passes the automated regressions; LU1WBA confirmed the focused physical verification of R02 on 2026-12-30. The stable image is the unchanged R02 binary. See the [exact image and release gate](verification/v040/README.md). BAT4 standalone HW3.1 battery reports: [issue #2](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues/2) and [issue #3](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues/3). Original F1 only; no F V2/V3, H or H4 compatibility is claimed.

**RC5:** reported intermittent loss of standalone S21 after closing a PC Link session, resolved by reboot with calibrations retained. RC5 performs an RF-only warm restart and invalidates volatile session/results. Host tests and ARM structural build pass; the maintainer reported successful hardware validation on 2026-12-27. The exact physical root cause remains unproven; the result is functional acceptance, not a metrology certification. See the [RC5 acceptance record](verification/rc05/README.md).

**RC4 integrates UX1–UX3, all maintainer-tested.** The exact RC4 image must separately pass the build and physical release gate: [RC4 final image](verification/rc04/final-image.md). Historical RC3 remains available for rollback.

This firmware is not a certified metrology instrument. RC1 hardware testing was performed by the maintainer on his original NanoVNA-F. See the detailed Spanish [RC validation record](verification/rc01/hardware.es.md) and [RC4 native regression logs](verification/rc04/ux-integration-native.log).

| Evidence | Status |
|---|---|
| S21, USB PC Link and NanoVNA Saver, Filter Check, TDR Auto Range | Functional hardware confirmation by maintainer |
| LPF and BPF AUTO detection | Functional hardware tests |
| HPF and BRF math, USB protocol, TDR math, UI/navigation | Native simulations/tests; physical HPF/BRF validation not established |
| Wideband TDR | Functional confirmation reported; no quantitative accuracy/dynamic range characterization |
| RC firmware source identity | Publication integrity manifest and automated tests included |
| ARM build | RC3 exact [image record](verification/rc03/final-image.md); UX1–UX3 [maintainer builds](verification/rc04/ux-baseline.md); exact RC4 build and physical checks: [release record](verification/rc04/final-image.md) |

RC1 memory reference: text 162204 B, data 140 B, bss 58456 B, `_ebss=0x2000e4e8`, `_estack=0x20010000`. 1496 B flash headroom, 6936 B stack space, 792 B above the 6144 B minimum. Actual maximum stack usage has not been measured.

Known limits: original F1 only; transmission correction is not full two-port SOLT; Filter Check values depend on span and calibration; AUTO may be ambiguous; TDR has spatial aliasing, window broadening and VF uncertainty; optional ULTRA has uncharacterized high-frequency residual errors and shares SOL slot 4 with This band only. Power interruption during shared calibration storage writes can cause data loss. Do not enlarge linker limits. No physical testing is claimed for other NanoVNA hardware variants.

Stable release gate: PASS by maintainer report for R01 full integration and R02 focused physical verification, as recorded in the exact image record. Physical HPF/BRF, quantitative TDR characterization and stack high-water remain documented limitations; they are not claims of the stable release. Fix only reproducible defects. Optional stack high-water measurement belongs in a separate diagnostic branch.

[Real hardware photographs](doc/rf-toolbox/photos) document operation of the instrument. Displayed readings are not independent metrological reference results.

## RC2 navigation correction

RC2 removes only the redundant Advanced shortcut, updates the build identity and documentation, and retains the original measurement algorithms, calibration storage and linker. Native regression results are recorded in `verification/rc02/`. The maintainer (LU1WBA) reports successful ARM compilation, installation and all nine physical regression checks on his original NanoVNA-F v1. The checks cover firmware identification, the six Advanced entries, entry to Transmission S21, Filter Check and its results pages, S21 magnitude/phase, USB/NanoVNA Saver, TDR Graph and calibration persistence after restart. All passed. This is functional validation, not a new metrological characterization.

Release image: `update.bin`, 162180 bytes; SHA256 `30966258c45d6b3e41ee2a7755b1b0f64b2289ac2ffa87b53b1b6d13ae87a3b5`. The image was identified by the maintainer as the tested binary and passed the structural F1 image check. Maximum stack usage has not been measured.

## RC3: hardware-tested exp3 baseline and release gate

The algorithms and RF/USB drivers of exp3 are frozen. The maintainer compiled exp3 with ARM GCC 14.2.1, installed it and reported all nine complementary physical tests passed on 16 December 2026: both zoom levels, distance and amplitude across scales, repeated acquisition, second peak, open/short/50 Ω terminations, removal of T and cross-tool S21/Filter Check/PC Link checks. Functional observations include location of multiple discontinuities and relative peak separation. Exact accuracy, dynamic range, stack high-water and physical HPF/BRF coverage remain unestablished.

Exp3 reference (not RC3): text 163040 B, data 140 B, bss 58464 B; BIN 163180 B, 660 B flash headroom; `_ebss=0x2000e4f0`, `_estack=0x20010000` (6928 B stack space, 784 B above minimum). No exp3 binary hash was supplied. See [hardware test record](verification/rc03/exp3-hardware.md), native exp3 logs in `verification/tdrx3/`, and RC3 native tests in `verification/rc03/`.

RC3 changes only version identity and About/credits in the functional firmware relative to exp3. Final ARM compilation and physical regression evidence is recorded separately in the [final release record](verification/rc03/final-image.md). Publication requires a completed record.

### Independent RC1 validation and Saver compatibility

N2EME reported successful standalone S21 THROUGH and nominal 10 dB attenuator measurements on another original NanoVNA-F. Saver 0.6.8 and 0.7.3 erroneously treat valid complex zero calibration readings as missing ([issue #866](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866)). On RC1 in RAW with a locally patched Saver 0.7.3, a fresh six-standard 1–500 MHz calibration (101 points) yielded THROUGH extrema −0.062/+0.017 dB; a nominal 10 dB attenuator read −10.000 dB at 1 MHz and −10.246 dB at 500 MHz ([Windows/USB update](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866#issuecomment-7754958490)). These are reporter-supplied functional results, not traceable accuracy specifications. Upstream acceptance and wider testing were pending at the time of the report. No firmware fix or replacement of genuine zeros is appropriate.

## RC4: UI & UX Refinement

Maintainer reports all three UX checklists passed; see [UX1](verification/ux1/README.md), [UX2](verification/ux2/hardware-maintainer.md), [UX3](verification/ux3/hardware-maintainer.md) and [integration record](verification/rc04/ux-baseline.md). RC4 changes version identity relative to UX3; a formatting-only change to the TDR key dispatcher and a simulator test removes misleading-indentation warnings without changing the control flow. No exact UX3 image hash supplied; the RC4 binary and its own hardware validation are recorded separately. No new metrological claims.
