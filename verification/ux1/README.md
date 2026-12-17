# UI refinement experiment 1 — resource optimization

Base: public tag `v0.4.0-RC3`, tree d00f7227c1090f780124465f36e88781a9352b88. The RC3 source ZIP was checked against the publication manifest; after importing the exact published final-image record, the manifest Git blob matched public RC3 (`952cce213425f06b3a4d240674ac52260cc85a6a`). All RC3 source files verified.

- Recode only the F1 `dt_font_big` 4-bit bitmap data with the existing RLE scheme. 15,259 → 10,115 bytes (5,144-byte saving). No removed glyphs, no metric changes, no modifications to either renderer or font header. The original generated file remains the input and is unchanged; other hardware targets continue to use it.
- Python generator compares each decoded glyph and all metrics, across all 9 fonts / 633 table entries. No third-party Python dependency. No new runtime buffers or tables.
- Host object comparison: text 58,624 → 53,480 bytes, data 216 unchanged, bss 0 unchanged. Clang Cortex-M3 font object comparison: 58,768 → 53,624 bytes, data/bss zero unchanged. This is an object-only cross compilation, NOT a full ARM GCC link or an installed image.
- Five regression suites passed with UBSan: TDR, filter, S21, USB and navigation. Navigation also passed with -Oz and TDR disabled. Rebuilt the navigation simulator using original raw font with the same UX1 version strings; all 15 PPM images were identical byte for byte to the packed build (see frame hash list). The filename `about_rc3` in the fixture is historical, the displayed version is UX1.
- ARM GCC is unavailable in the preparation environment. The `arm-build-plan.log` is a dry run only. The expected flash saving is based on the linked font symbol; alignment, compiler layout and version changes may affect final size. The use of RLE for this font may change CPU time: physical refresh and boot performance are pending.
- RC3 final image record remains historical. UX1 has NOT passed ARM link or physical tests yet. No release or remote branch changes.

## Next checks (hardware)

1. ARM GCC 14.2.1 default build: image size, SHA256, `_ebss` and `_estack`; keep the stock linker maximum 163840 and minimum stack reserve 6144 bytes.
2. Boot, splash, About identity `V0.4-UX1`, cold start and touch calibration legibility (do not unnecessarily overwrite existing touch calibration).
3. Scroll main and Advanced menus, Settings, list views, calibration guidance and Filter Check result pages; all themes, left/right jog and touch. Watch for slower redraw, clipping or leftover pixels. Compare with RC3 on the same unit. No need to reset calibration to test display.
4. S11 and S21 calibrated known standards, TDR full/zoom/return, PC Link, power cycle and saved calibration persistence. No changed RF logic, but verify integration.
5. If slow rendering or failure, rebuild with `F1_FONT=../NANOVNA_F_V2/dt_fonts_x15.c` after clean as an A/B control, or revert to the released RC3. Do not publish UX1 as a release.

## Subsequent maintainer hardware report

All nine UX1 checks passed. ARM size: text 157856, data 140, bss 58464; BIN 157996 bytes, 5844 bytes free. `_ebss=0x2000e4f0`, `_estack=0x20010000`; stack space 6928 bytes. No exact UX1 image SHA256 supplied. Earlier pending statements above describe the preparation-time state.
