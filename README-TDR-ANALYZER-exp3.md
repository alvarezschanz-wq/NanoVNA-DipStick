# DipStick-F RF Toolbox — TDR Analyzer exp3

> Historical development record; see BUILD.md and VALIDATION.md for RC3.

Experimental original NanoVNA-F v1 only; base public RC2, via exp2. No firmware binary is included. Public RC2 remains unchanged.

## Why exp3

The maintainer reported exp2 overflows the vendor bootloader's 160 KiB Flash region by 88 bytes, both with the default and APP_OPT=-Oz. The Makefile dry-run confirms the option is propagated to dipstick.c. Changing compiler optimization alone did not solve the reported problem. No bootloader or linker change, no feature removal, no LTO.

- Condensed help and menu descriptions (TDR, S21, Filter Check, Advanced and general navigation), keeping calibration, RF safety, aliasing and interpretation cautions. Full manuals are retained. Other original tools and menu entries are retained. Some help strings are in shared source files; the target for this package is only F1.
- On first ZOOM, evaluate only the requested distance region, instead of computing a full transform and then immediately replacing it. The transform validates all input before writing to the curve; failed acquisition or invalid samples preserve the last valid curve. Keep the same selected calibrated S11 spectrum in measured[1], invalidate S21 cached data, and restore all S11 properties. Subsequent zooms and BACK reuse the cached spectrum. No additional RF points, buffers, calibration writes or VF changes.
- Use one shared non-inlined, non-cloned transform and peak-offset helper (GCC attributes); compute the peak offset once when building the screen. Both zoom levels, autoscaling, PEAK and original Auto Range preserved. No measurement algorithm or window change beyond removing the redundant evaluation.
- Both startup and About markers now identify TDRx3; checker and paths updated. The RC2 public documentation and earlier exp2 records remain historical references.

## Evidence

Native GCC 14.2.0 with UBSan: TDR, S21, Filter Check, USB logic, navigation and navigation without TDR pass. Added invalid RF sample/recovery and unchanged curve tests and help screen clipping tests. Ideal 100-reflector test: maximum discrete error 19.644 mm, parabola 0.128 mm, localized evaluation 0.128 mm. Not physical accuracy. An intermediate native size comparison under the same options (without sanitizers, before additional test-only code) showed text 171798 -> 171062 B (-736 B), data and bss unchanged. Not a target size estimate. No ARM GCC available; ARM size, RAM/stack and physical testing pending. See verification/tdrx3 for logs. Dry-run build plans are not real ARM builds.

## Build (from extracted root, WSL)

```sh
sha256sum --quiet -c verification/publication-files.sha256
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
arm-none-eabi-size NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-TDR-Analyzer-exp3.elf
stat -c '%s bytes' NANOVNA_F/build/flash-tdrx3/update.bin
arm-none-eabi-nm -n NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-TDR-Analyzer-exp3.elf | grep -E ' (_ebss|_estack)$'
(cd NANOVNA_F/build/flash-tdrx3 && sha256sum -c SHA256SUMS.txt)
```

Keep default APP_OPT=-Os, GFX_OPT=-Oz. If linking still fails, provide the generated `NANOVNA_F/build/NanoVNA-F_DipStick-V0.4-TDR-Analyzer-exp3.map` and full build output. Do not enlarge Flash, relax stack assertions, or bypass the image check. Before flashing verify image <=163840 bytes and stack reservation >=6144 bytes; prefer >=512 bytes free Flash. Actual stack high-water remains unmeasured. Repeat exp2 hardware gates, including first zoom acquisition, second zoom without RF, BACK, invalid/failing sweep recovery, S21/USB/Filter Check after zoom and calibration persistence. No public release or remote Git changes.
