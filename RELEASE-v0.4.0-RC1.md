# DipStick-F RF Toolbox v0.4.0-RC1

**Pre-release · Original NanoVNA-F v1 (STM32F103VE) only**

RF Toolbox expands the useful life of the existing hardware and makes practical RF measurements easier, while preserving the standalone, easy-to-use DipStick experience.

- Vector S21: use both RF ports to characterize RF networks directly on the instrument.
- USB PC Link: perform segmented sweeps and document measurements with NanoVNA Saver.
- Universal Filter Check: reduce manual calculations when characterizing low-pass, high-pass, band-pass and band-reject filters.
- Graphical TDR Auto Range: select a cable and measure; inspect reflections at different distance scales without manually configuring the frequency range.

This release freezes the functionally hardware-tested alpha3e code, with native regression tests and improved publication documentation. No hardware modifications or bootloader replacement are required on the tested unit. The internal build identification remains alpha3e. This is a release candidate, not a metrological certification.

**Do not install on NanoVNA-F V2/V3, H or H4.** Read the build guide, user manual and known limitations before installation. If alpha3e already works on your instrument, no update is needed.

Thanks to HamRadioDude, DiSlord, edy555 and the NanoVNA community. GNU GPL v3; full corresponding source is in this repository.
