# DipStick-F RF Toolbox

**Extended firmware for the original NanoVNA-F (first generation)** · **v0.4.0-RC1**

[Español](README.es.md) · [Build](BUILD.md) · [User manual](USER-MANUAL.md) · [Validation](VALIDATION.md) · [Changelog](CHANGELOG-RF-TOOLBOX.md)

RF Toolbox extends the original [NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick) firmware to make better use of the existing NanoVNA-F hardware. The goal is to turn a portable antenna analyzer into a more versatile RF diagnostic instrument for the bench and the field, while preserving DipStick's simplicity and standalone operation. No hardware modification or replacement of the original bootloader is required on the tested unit.

## What it adds, and why

| Capability | Benefit |
|---|---|
| Vector S21 transmission | Use both RF ports to measure the magnitude and phase of passive RF networks, with transmission calibration, without a PC. |
| USB PC Link | Use NanoVNA Saver for segmented sweeps, detailed computer-assisted analysis and measurement documentation. |
| Universal Filter Check | Reduce manual calculations when characterizing LPF, HPF, BPF and BRF responses; automatic classification or manual selection. |
| Graphical TDR with Auto Range | Locate reflections in coaxial cables and transmission lines without manually configuring sweep frequencies. Select the cable or velocity factor and measure; switch between acquired distance views without repeating the sweep. |

The original S11 tools, Antenna Check, Cable Check and Coax Test are retained. The project prioritizes ease of use, extending hardware life and retaining the original user experience.

## Screenshots

| Filter Check (simulated BPF) | TDR Auto Range (simulated) |
|---|---|
| ![Filter Check simulator](verification/filter_alpha2/Filter_Check_BPF_sim.png) | ![TDR simulator](verification/alpha3d/TDR_AUTO_sim.png) |

[Physical CW filter measurement with NanoVNA Saver (20 segments)](verification/hardware-20261214/NanovnaSaver_DipStick_USB_20segmentos.webp). Simulator screenshots are not physical measurements.

## Compatibility and status

> **Only for the original NanoVNA-F v1 based on STM32F103VE, using the F1 build. Do not flash this image onto NanoVNA-F V2/V3, H or H4.** Other hardware targets in the inherited source tree are not part of this release's validation.

RC1 freezes the functionally tested alpha3e firmware. Native mathematical, protocol and navigation regression tests are included. This is a release candidate, not a metrological certification. Read [known limitations](VALIDATION.md) and the [installation instructions](BUILD.md) before flashing. A binary built from this source retains the alpha3e internal identifier deliberately.

## Getting started

1. Read [BUILD.md](BUILD.md) for toolchain requirements and safe installation.
2. Read [USER-MANUAL.md](USER-MANUAL.md) for calibration and operation.
3. Report issues in this fork, if Issues are enabled, with hardware revision, firmware ID and a reproducible sequence. Do not attach private information or calibration dumps unnecessarily.

## Credits and license

Based on HamRadioDude's NanoVNA-DipStick, tag [f-0.1](https://github.com/HamRadioDude/NanoVNA-DipStick/releases/tag/f-0.1) (`e69af70724b7abc4de6ca1adeb8793e85fff44a9`), which builds on DiSlord's NanoVNA-D and edy555's NanoVNA. RF Toolbox development and hardware validation: Leonardo (LU1WBA), with AI-assisted development and testing. See [AUTHORS.md](AUTHORS.md). Distributed under [GNU GPL v3](LICENSE); original third-party notices are retained.

The [historical upstream README](README-UPSTREAM.md) and original manuals are preserved for reference; they are not installation instructions for RF Toolbox.
