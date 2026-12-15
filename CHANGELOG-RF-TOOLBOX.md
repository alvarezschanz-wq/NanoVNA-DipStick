# RF Toolbox changelog

Dates and versions refer to the independent F1 development, not upstream releases.

## v0.4.0-RC1 — 2026-12-15

Frozen from the hardware-tested alpha3e snapshot. No functional changes. Publication documentation and source manifest only. Retains original bootloader and firmware identifiers.

## v0.4 RF Toolbox

- alpha2: universal Filter Check (AUTO and four filter types); subsequent revisions repaired navigation/packaging and enforced the original 160 KiB bootloader limit.
- alpha2d: restored PC Link RF acquisition optimization after a regression; physical USB measurements confirmed.
- alpha3a: graphical bandpass-impulse TDR, Hann window, marker and calibrated S11 acquisition.
- alpha3b: wider VHF/UHF range and peak positioning.
- alpha3c: automatic saved SOL recovery, restoration of prior active properties.
- alpha3d: simplified cable/VF interface, automatic multi-band acquisition, two cached views; manual frequency profiles removed.
- alpha3e: optional third calibrated wideband view, slot replacement confirmation and calibration status/keyboard warning fixes.

## v0.3.0-RC1

USB CDC PC Link and NanoVNA Saver compatibility, including segmented and continuous sweeps. Preserved autonomous measurements after disconnecting.

## v0.2

Vector S21 on the second RF port, independent transmission calibration, magnitude and phase views. Reused measurement memory and stabilized workspace behavior.

## Base: upstream f-0.1

Original NanoVNA-F port of NanoVNA-DipStick. See [upstream history](https://github.com/HamRadioDude/NanoVNA-DipStick/releases/tag/f-0.1) and [CHANGELOG-DT.md](CHANGELOG-DT.md) for earlier work.
