# Validation and known limitations — v0.4.0-RC2

This is a functional release candidate, not a certified metrology instrument. RC1 hardware testing was performed by the maintainer on his original NanoVNA-F. See the detailed Spanish [RC validation record](VALIDACION-V0.4.0-RC1.md) and [native regression logs](verification/rc04/native-tests.log).

| Evidence | Status |
|---|---|
| S21, USB PC Link and NanoVNA Saver, Filter Check, TDR Auto Range | Functional hardware confirmation by maintainer |
| LPF and BPF AUTO detection | Functional hardware tests |
| HPF and BRF math, USB protocol, TDR math, UI/navigation | Native simulations/tests; physical HPF/BRF validation not established |
| Wideband TDR | Functional confirmation reported; no quantitative accuracy/dynamic range characterization |
| RC firmware source identity | Publication integrity manifest and automated tests included |
| ARM build | RC1 reference hardware build: 162344-byte BIN; no independent ARM rebuild or tested binary hash in this source package |

RC1 memory reference: text 162204 B, data 140 B, bss 58456 B, `_ebss=0x2000e4e8`, `_estack=0x20010000`. 1496 B flash headroom, 6936 B stack space, 792 B above the 6144 B minimum. Actual maximum stack usage has not been measured.

Known limits: original F1 only; transmission correction is not full two-port SOLT; Filter Check values depend on span and calibration; AUTO may be ambiguous; TDR has spatial aliasing, window broadening and VF uncertainty; optional ULTRA has uncharacterized high-frequency residual errors and shares SOL slot 4 with This band only. Power interruption during shared calibration storage writes can cause data loss. Do not enlarge linker limits. No physical testing is claimed for other NanoVNA hardware variants.

Before a stable release: normal bench/field use, repeated power cycles and tool transitions, independent load/known-length checks across TDR views, physical HPF/BRF checks, prolonged Saver sessions. Fix only reproducible defects in a new RC. Optional stack high-water measurement belongs in a separate diagnostic branch.

[Real hardware photographs](doc/rf-toolbox/photos) document operation of the instrument. Displayed readings are not independent metrological reference results.

## RC2 navigation correction

RC2 removes only the redundant Advanced shortcut, updates the build identity and documentation, and retains the original measurement algorithms, calibration storage and linker. Native regression results are recorded in `verification/rc02/`. The maintainer (LU1WBA) reports successful ARM compilation, installation and all nine physical regression checks on his original NanoVNA-F v1. The checks cover firmware identification, the six Advanced entries, entry to Transmission S21, Filter Check and its results pages, S21 magnitude/phase, USB/NanoVNA Saver, TDR Graph and calibration persistence after restart. All passed. This is functional validation, not a new metrological characterization.

Release image: `update.bin`, 162180 bytes; SHA256 `30966258c45d6b3e41ee2a7755b1b0f64b2289ac2ffa87b53b1b6d13ae87a3b5`. The image was identified by the maintainer as the tested binary and passed the structural F1 image check. Maximum stack usage has not been measured.
