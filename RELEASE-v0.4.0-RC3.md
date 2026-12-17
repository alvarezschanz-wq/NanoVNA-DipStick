# DipStick-F RF Toolbox v0.4.0-RC3

**Independent pre-release · Original NanoVNA-F v1 (STM32F103VE) only**

Based on HamRadioDude's NanoVNA-DipStick; independently maintained by LU1WBA. Not an official DipStick release. Report RF Toolbox issues in this fork.

### What's new

- TDR Analyzer: sub-sample peak estimation, PEAK search, two mathematical zoom levels and automatic vertical scaling. First zoom reacquires the selected calibrated band; subsequent zoom and return to full view reuse the captured spectrum.
- Compact help and TDR implementation; preserve previous curve on failed zoom acquisition.
- Retain vector S21, tracking/isolation calibration, USB PC Link, universal Filter Check and original S11 tools. No bootloader or linker changes.
- Updated bilingual illustrated manuals and explicit independent-build identification.

The exp3 baseline passed nine complementary physical checks. See [validation](VALIDATION.md) and [final image record](verification/rc03/final-image.md) for RC3-specific evidence. Zoom spacing is not physical resolution or accuracy; impulse magnitude cannot distinguish ideal open from short.

**Known host-side issue:** Saver 0.6.8/0.7.3 may silently skip S21 correction when a valid calibration sample equals complex zero ([#866](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866)). Thanks to N2EME for independent RC1 testing and the Saver patch investigation; no firmware change is required.

Read [BUILD.md](BUILD.md), [English manual](USER-MANUAL.md), [Spanish manual](USER-MANUAL.es.md) and validation before installation. Use only the verified `update.bin` and original update procedure. Do not install on NanoVNA-F V2/V3, H or H4. GNU GPL v3. Thanks to HamRadioDude, DiSlord, edy555, BH5HNU and the NanoVNA community.
