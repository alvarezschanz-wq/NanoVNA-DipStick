# RF Toolbox changelog

## v0.4.0 — first stable release (F1 only), 2026-12-30

- Merge the individually hardware-tested RC5 and BAT4 branches from their common RC4 base.
- Keep the RC5 PC Link RF warm restart, protocol 0.3.0 and standalone local calibration recovery.
- Integrate BAT4 boot-only x2/x11.1 battery divider detection, conditional weak PA15 probe, voltage EMA and About diagnostics.
- No changes to measurement algorithms, stored formats, bootloader, linker or non-F1 targets.
- Integrated R01 native, ARM and maintainer physical functional checks passed on 2026-12-30.
- Final R02: remove promotional donation/social QR codes and captions from F1 About only, retaining GPL v3 attribution, version and battery diagnostics. Native and ARM checks passed; LU1WBA confirmed the focused R02 physical checks on 2026-12-30. The released binary is identical to R02. See [v0.4.0 record](verification/v040/README.md).

## v0.4.0-RC5 — release candidate, F1 hardware accepted by maintainer

- F1 only: detach PC Link, discard CDC command/scan/stream and PC correction state, invalidate shared S11/S21 samples and incomplete S21 ISO state. Preserve local grid, slot, calibration tables and Flash.
- Warm RF restart on exit: stop only SPI2/I2S RX and DMA1 channel 4, reset SPI2, reuse the established RF initialization, invalidate synth/codec shadows, force reflection and restore local start frequency. Report a failed restart in the RF Toolbox menu.
- Preserve protocol 0.3.0, USB identity, bootloader/linker, Flash layout and measurement algorithms. Compatible in protocol with DipDesk RF Toolbox RC1 and NanoVNA Saver; F1 physical regression reported successful by LU1WBA on 2026-12-27.
- Extend native USB/S21 regression tests and add mocked I2C tests of the actual Si5351/AIC3204 cache reinitialization. See [RC5 record](verification/rc05/README.md).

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
