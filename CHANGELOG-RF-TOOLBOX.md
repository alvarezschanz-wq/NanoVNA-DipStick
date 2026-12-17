# RF Toolbox changelog

## v0.4.0-RC4 — release candidate

- Consolidate hardware-tested UX1/UX2/UX3: lossless F1 big-font RLE; clearer calibration state and SOL cancel recovery; correct Tune coverage; global Metric/Imperial; RF Toolbox menu and consistent TDR axes; exact volatile Coax Test length.
- Preserve calibrated measurement algorithms, USB, stored formats, original bootloader and linker. No new measurement tools.
- Update bilingual manuals, credits and validation. Exact RC4 image gated separately.
- Clarify TDR key-dispatch and simulator-test indentation; no functional change.

## V0.4-UX3 — experimental (not a release)

- Global units, menu organization and Coax Test length preservation. Maintainer hardware checklist PASS.

## V0.4-UX2 — experimental (not a release)

- Antenna Check / Tune: no positive or negative verdict from uncalibrated or starter readings.
- Restore saved SOL and sweep grid on cancelled calibration; Tune correction disabled outside saved SOL coverage.
- Exact calibration row status, band label and BACK navigation fixes.

## V0.4-UX1 — experimental (not a release)

- F1-only lossless RLE packing of the big font; existing font source and renderers retained.
- No UI/measurement/calibration changes except the experimental identity. See verification/ux1 for native tests and subsequent hardware PASS report.

## v0.4.0-RC3 — release candidate

- Graphical TDR: local parabolic peak estimation, PEAK search, two mathematical zoom levels and automatic vertical scale.
- Compact help and shared transform code; retain previous curve on invalid zoom acquisition. Preserve RF/USB drivers, S21, Filter Check and calibration storage from exp3/RC2.
- Explicit independent-build identification, bilingual manuals and Saver #866 compatibility note; acknowledge N2EME's independent RC1 tests.
- No bootloader or linker changes. See validation for final build status.

## v0.4.0-RC2 — 2026-12-16

- Remove the redundant Filter Check entry from Advanced. Filter Check and Filter type remain in Transmission S21 setup.
- Update both user manuals and the Advanced menu illustration. RF algorithms, calibration storage, bootloader limits and compiler optimization are unchanged.

## v0.4.0-RC1 — 2026-12-15

First public RF Toolbox release candidate for the original NanoVNA-F v1, based on upstream `f-0.1`.

- Vector S21: magnitude and phase measurement, tracking/isolation calibration and markers.
- USB PC Link: NanoVNA Saver compatibility and segmented sweeps.
- Universal Filter Check: automatic or manual LPF, HPF, BPF and BRF characterization.
- Graphical TDR Auto Range: select coaxial cable or velocity factor, measure and inspect the available calibrated distance views.
- Original S11 tools, standalone operation and original bootloader retained; no hardware modifications required on the tested unit.
- Native regression tests, functional hardware validation and bilingual documentation. See [VALIDATION.md](VALIDATION.md) for limitations.

Future public changes will be recorded here.
