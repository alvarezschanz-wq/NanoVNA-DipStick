# DipStick-F RF Toolbox v0.4.0-RC4

**Independent pre-release · Original NanoVNA-F v1 (STM32F103VE) only**

Based on HamRadioDude's NanoVNA-DipStick; independently maintained by LU1WBA. Not an official DipStick release. Please report RF Toolbox issues in this fork.

### UI & UX refinement

- Lossless F1 font packing: all glyphs and metrics preserved, with no extra runtime font buffer.
- Clearer calibration status: no qualitative antenna verdict or tune advice from starter/uncalibrated readings. SOL cancel restores matching saved correction and sweep; Tune correction follows frequency coverage. No changed SOL equations or slot allocation.
- Global Metric / Imperial in Settings, used by Cable Check, Coax Test, loss table and all TDR views; physical Coax Test length preserved across conversions.
- RF Toolbox menu replaces Advanced. TDR Analyzer, vector S21, Filter Check and modal USB PC Link remain available. Filter Check is inside Transmission S21.
- Retains RC3 peak estimation and mathematical zoom. No new measurement engines, persistent layout, linker or bootloader changes.
- Updated bilingual illustrated manuals and credits. Thanks to the H4 upstream community for UI and calibration-state ideas.

UX1–UX3 passed maintainer hardware checks. The UX3 baseline BIN was 159604 bytes, 3544 bytes smaller than RC3; see [validation](VALIDATION.md) and [RC4 exact image record](verification/rc04/final-image.md) for the release-specific build and test evidence. Not a traceable accuracy specification; TDR zoom spacing is not physical resolution. Actual peak stack use has not been measured.

**Known host-side issue:** Saver 0.6.8/0.7.3 may silently skip S21 correction with genuine zero calibration samples ([#866](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866)). Thanks to N2EME for independent RC1 testing and host-side patch investigation. No firmware workaround is appropriate.

Read [build/install](BUILD.md), [English manual](USER-MANUAL.md), [Spanish manual](USER-MANUAL.es.md) and validation before use. Use only the verified update.bin on compatible original NanoVNA-F v1. Not for F V2/V3, H or H4. GNU GPL v3.
