# RF Toolbox changelog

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
