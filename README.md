# DipStick-F RF Toolbox

**Extended firmware for the original NanoVNA-F (first generation)** · **v0.4.0**

**Independent community build, not an official DipStick release.** Maintained by Leonardo (LU1WBA); report RF Toolbox issues in [this fork](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues), not upstream.

[Español](README.es.md) · [Build](BUILD.md) · [User manual](USER-MANUAL.md) · [Validation](VALIDATION.md) · [Changelog](CHANGELOG-RF-TOOLBOX.md)

RF Toolbox extends the original [NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick) firmware to make better use of the existing NanoVNA-F hardware. The goal is to turn a portable antenna analyzer into a more versatile RF diagnostic instrument for the bench and the field, while preserving DipStick's simplicity and standalone operation. No hardware modification or replacement of the original bootloader is required on the tested unit.

## What it adds, and why

| Capability | Benefit |
|---|---|
| Vector S21 transmission | Use both RF ports to measure the magnitude and phase of passive RF networks, with transmission calibration, without a PC. |
| USB PC Link | Use NanoVNA Saver or [DipDesk RF Toolbox](https://github.com/alvarezschanz-wq/DipDesk) for segmented sweeps, computer-assisted analysis and documentation. |
| Universal Filter Check | Reduce manual calculations when characterizing LPF, HPF, BPF and BRF responses; automatic classification or manual selection. |
| Graphical TDR with Auto Range | Locate reflections in coaxial cables and transmission lines without manually configuring sweep frequencies. Select the cable or velocity factor and measure; switch between acquired distance views without repeating the sweep. Estimate peaks and zoom locally. |

The original S11 tools, Antenna Check, Cable Check and Coax Test are retained. The project prioritizes ease of use, extending hardware life and retaining the original user experience.

## Real hardware in use

Photographs of the NanoVNA-F in actual operation.

<p align="center">
  <a href="doc/rf-toolbox/photos/bench-filter.jpg"><img src="doc/rf-toolbox/photos/bench-filter.jpg" alt="Original NanoVNA-F connected to a filter under test" width="360"></a>
</p>

<p align="center"><em>Standalone RF measurements on the original hardware.</em></p>

| Vector S21 | Universal Filter Check |
|:---:|:---:|
| <a href="doc/rf-toolbox/photos/s21-magnitude.jpg"><img src="doc/rf-toolbox/photos/s21-magnitude.jpg" alt="S21 magnitude of a CW filter" width="260"></a> | <a href="doc/rf-toolbox/photos/bpf-results.jpg"><img src="doc/rf-toolbox/photos/bpf-results.jpg" alt="BPF characterization results" width="260"></a> |
| Magnitude response of a CW filter around 4.432 MHz. | On-device filter parameters, without manual calculations. |

| Graphical TDR | USB PC Link |
|:---:|:---:|
| <a href="doc/rf-toolbox/photos/tdr-detail.jpg"><img src="doc/rf-toolbox/photos/tdr-detail.jpg" alt="TDR detail view on the physical instrument" width="260"></a> | <a href="doc/rf-toolbox/photos/pc-link.jpg"><img src="doc/rf-toolbox/photos/pc-link.jpg" alt="NanoVNA-F connected to NanoVNA Saver" width="260"></a> |
| Distance-domain reflection; the marker reads 1.04 m. | Computer-assisted measurement with NanoVNA Saver. |

The [complete illustrated user manual](USER-MANUAL.md) includes step-by-step calibration, controls, measurement examples and troubleshooting. Additional real photographs are in [the hardware gallery](doc/rf-toolbox/photos). See also the [actual CW filter sweep in NanoVNA Saver (20 segments)](verification/hardware-20261214/NanovnaSaver_DipStick_USB_20segmentos.webp). Displayed readings illustrate operation; they are not certified accuracy or resolution results.

## Compatibility and status

> **Only for the original NanoVNA-F v1 based on STM32F103VE, using the F1 build. Do not flash this image onto NanoVNA-F V2/V3, H or H4.** Other hardware targets in the inherited source tree are not part of this release's validation.

**v0.4.0 integrates RC5 and BAT4.** RC5 restores the RF subsystem after PC Link exit; BAT4 detects the battery divider (x2 or x11.1) at startup, smooths the battery percentage and provides raw diagnostics in Settings → About. Both components were individually accepted on physical F1 hardware; BAT4 also received two positive HW3.1 battery reports. The integrated R01 image passed native regressions, the ARM build and the maintainer's physical functional tests on 2026-12-30. The final R02 About-only change removes the upstream donation and social-media QR codes while retaining credits, licensing and battery diagnostics. All automated regressions passed, and LU1WBA confirmed the final focused R02 physical checks on 2026-12-30. This is the first stable release; the distributed image is the tested R02 binary, unchanged. See the [v0.4.0 integration record](verification/v040/README.md). PC Link 0.3.0, calibration formats, measurement algorithms, bootloader and Flash layout are unchanged.

RC4 consolidates the maintainer-tested UX1, UX2 and UX3: lossless font packing, clearer SOL states, cancel recovery, global units and the RF Toolbox menu. RC3 TDR peak estimation and zoom are retained. Filter Check remains under **RF Toolbox → Transmission S21 → Filter Check**. See [validation](VALIDATION.md) and the [RC4 image record](verification/rc04/final-image.md) for the exact build status. A host-side calibration issue in Saver 0.6.8/0.7.3 is documented in [issue #866](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866); no firmware change is required. Read the [known limitations](VALIDATION.md) and [installation instructions](BUILD.md) before updating the instrument.

## Getting started

1. Read [BUILD.md](BUILD.md) for toolchain requirements and safe installation.
2. Read [USER-MANUAL.md](USER-MANUAL.md) for calibration and operation.
3. Report issues in this fork, with hardware revision, firmware ID and a reproducible sequence. Do not attach private information or calibration dumps unnecessarily.

## Credits and license

Based on [HamRadioDude's NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick), with thanks to DiSlord, edy555 and the wider NanoVNA community. RF Toolbox development and hardware validation: Leonardo (LU1WBA), with AI-assisted development and testing. See [AUTHORS.md](AUTHORS.md). Distributed under [GNU GPL v3](LICENSE); original third-party notices are retained.

