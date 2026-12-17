# DipStick-F RF Toolbox — TDR Analyzer exp2

> Historical development record; see BUILD.md and VALIDATION.md for RC3.

**Experimental local build, not a public release. Original NanoVNA-F v1 (STM32F103VE) only.**

Base: public tag `v0.4.0-RC2`, commit `392f6a3783fcf75d8f10b88e1dd0627d9ff4bfe3`. The RC2 snapshot was reconstructed and verified against the GitHub blob ID `19c159db9c7029d3db3d7db030e02fdae5d78ffd` of its complete publication SHA256 manifest. The RC2 menu correction, SOL/S21 calibration storage, RF and USB drivers, and linker are retained. The RC2 documentation and release records in this tree refer to the public baseline, not validation of this experimental binary.

## Scope

- Three-point parabolic log-magnitude peak estimate, PEAK search and direct localized inverse transform. `DISTANCE~` indicates a sub-sample estimate; it does not guarantee accuracy.
- From a full TDR curve, select the desired reflection with the physical jog/touch marker or PEAK. ZOOM acquires the selected calibrated band once, then evaluates a window four times the nominal resolution. Press ZOOM again for one nominal resolution; further presses recenter. The zoom searches the maximum within its window. BACK restores the full curve from the cached complex samples. Use VIEW to change band in the full view; SCAN refreshes acquisitions. The original full-view marker remains accessible via jog/touch. Long central press returns from zoom; short central press zooms further in zoom mode.
- Automatic vertical scale in zoom; no RF bandwidth increase or resolution claim. For ULTRA, VF 0.66 and 201 RF points, nominal scale is 78.8 mm and zoom 2 display spacing approximately 0.394 mm. The Hann window broadens peaks. Aliasing, calibration, dispersion and VF uncertainty remain. Do not confuse position estimation with resolving close reflections.
- First ZOOM repeats the acquisition of the selected band and reuses the inactive `measured[1]` buffer. Later zoom operations need no RF acquisition. Other cached band curves remain available. S21's cached live result is invalidated; calibration records are not changed.
- No new VF precision, phase slope, segmentation or averaging. No changes to bootloader limits.

## Build (WSL)

```sh
sha256sum --quiet -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-TDR-Analyzer-exp2.elf
stat -c '%s bytes' NANOVNA_F/build/flash-tdrx2/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-TDR-Analyzer-exp2.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-tdrx2 && sha256sum -c SHA256SUMS.txt)
```

Default ARM optimizations: `-Oz` for `dt_screens.c` and `dt_gfx.c`, `-Os` for `dipstick.c`, `-O2` for remaining units; existing explicit PC RF optimization pragmas retained. If the image does not fit or the margin is inadequate, a clean rebuild with `make -C NANOVNA_F prepare-update APP_OPT=-Oz` is available. Do not bypass the linker or image checks. ARM GCC 14.2.1 is the maintainer's compiler. Native GCC 14.2.0 tests passed, including navigation with `HOST_NAV_OPT=-Oz`, and with TDR disabled. No ARM compiler was available here, so ARM link size, stack margin and hardware validation remain pending. Build-plan logs are dry runs, not successful ARM compilations. The image checker requires both the startup and About version marker `V0.4-TDRx2` (the About marker is a substring of the startup marker; inspect About separately on hardware), and TDR ZOOM. No compiled firmware is included.

## Hardware test gates

1. Verify successful ARM link, image check, size <=163840 bytes, and `_estack - _ebss >=6144` bytes; maximum stack use is not known. Prefer at least 512 bytes of flash headroom. Do not install until reviewed.
2. Verify startup and About, Advanced's six entries, Filter Check only under S21, original tools and S11/S21 calibrations.
3. Measure a known coax using OVERVIEW, DETAIL and ULTRA as available. Use PEAK, ZOOM twice, jog/touch, PEAK again and BACK. Compare repeat sweeps and the full/zoom estimates; test near launch, weak and multiple echoes, and absence of a valid calibration.
4. Repeat S21, Filter Check and USB/Saver after zooming, and after returning to TDR. Check saved calibrations survive restart. Test prolonged repeated operation and report any slow UI or unexpected peak shift. Compare physical readings to known lengths; ideal simulator results do not establish hardware accuracy.

See `verification/tdrx2/` for native tests and simulated displays. Public RC2 remains unchanged. For a Git experiment, apply the companion binary patch to a clean local branch from `v0.4.0-RC2`; do not push to `rf-toolbox` or tag a release.
