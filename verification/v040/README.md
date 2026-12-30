# v0.4.0 — stable release validation (R01 + R02)

Scope: original NanoVNA-F v1, STM32F103VE, including tested original-F hardware revisions. No NanoVNA-F V2/V3, H/H4, or multiplatform branch is included. Both R01 and R02 use the intended release identity V0.4.0. R01 and R02 are internal test labels, not public tags. The final verified R02 binary is the v0.4.0 stable release image; the publication documentation commit does not change firmware source.

## Source and verification

- RC4 common base: `1f1ccd2c96ab7e30c9fa7a875a80a8f32fa4f283`.
- Parent 1, RC5: `26621b54a2a1dc0424bb4d7e6a7ad37669d566ba` (maintainer physical acceptance).
- Parent 2, BAT4: `ca4858bd73fa0463c4e2cf40297f664d99cad341` (maintainer and independent battery reports).
- Conflict resolution retains both changes; shared F V2 source paths contain existing F1-conditional code, not changes to the F V2 target. The RF restart code is identical to RC5; battery driver and tests are identical to BAT4 except version identity tests. No new features, calibration format, linker, bootloader or persistent Flash changes.
- Native GCC 14.2.0, UBSan: fonts, TDR, filter, S21, USB, navigation, RF restart and battery all PASS. Includes 1722 synthetic battery conversion combinations, register mocks, five themes, repeated USB handoff with identical calibration storage.
- ARM xPack GCC 14.2.1 20241119, default APP_OPT=-Os GFX_OPT=-Oz; build and image checker PASS, no compiler warnings. ELF text 159948 B, data 144 B, bss 58544 B.
- Exact `update.bin`: 160092 bytes; stock maximum 163840; margin 3748 bytes.
- `_ebss=0x2000e540`, `_estack=0x20010000`: static stack reservation 6848 B, 704 B above required 6144. Actual peak usage not measured.
- SHA-256: `b9eefb8f8c2b1d0f80b65f3b6049a0f61cf5021359c3a396b5807db6e49c0229`.
- A second clean ARM build produced the identical SHA-256. Historic RC5/BAT4 binaries pass their own selectors but are rejected by the strict v0.4.0 selector.
- Logs: [native](native.log), [ARM build](arm.log). Checks do not constitute physical testing.

## R01 physical acceptance — PASS (maintainer report, 2026-12-30)

LU1WBA reported that all physical tests were validated on 2026-12-30. The following is the R01 checklist; the report was general, not a detailed individual measurement log. No new independent HW3.1 testing of the integrated image was reported. Keep verified RC5/BAT4 for rollback; only install update.bin via the normal original-F update-drive procedure, stable power, no update.all or Flash erase.

1. Boot without USB and verify About V0.4.0, plausible BAT RAW/divider and all three buttons. Check the battery percentage and diagnostics after 60 s.
2. Charge/connect USB and disconnect; wait 45–60 s for normal smoothing. Navigate and verify percentage is coherent; no reset or lost configuration.
3. Reuse the stored local SOL/S21 calibrations. Check S11 antenna/load, S21 CW filter, Filter Check and TDR with a known cable.
4. Enter PC Link, measure using DipDesk or Saver, stop acquisition and disconnect, unplug and press the middle key. Without rebooting, repeat standalone S21 and Filter Check; verify consistent results and retained calibrations.
5. Repeat PC Link twice (include cable unplug while a session is open if convenient). Power-cycle and confirm calibration persistence. Record failures exactly; keep the candidate unpublished if any regression occurs.
6. If an HW3.1 tester is available, request the same image (especially battery, charging and keys). Until such a report arrives, distinguish standalone BAT4 HW3.1 acceptance from exact v0.4.0 HW3.1 acceptance.

The maintainer requested removal of the upstream donation and social-media QR codes before stable release. R02 below is the resulting candidate; the R01 acceptance remains historical evidence of RC5 + BAT4 functionality. Keep RC5, BAT4 and earlier releases and tags as historical rollback points. No metrological certification or untested model support is implied.

## R02 — About cleanup, accepted stable image

- Based on the accepted R01 merge `29c2c30de2b79e95abd8e1efe5220d9b45d189b7`. R02 firmware source commit: `3033be7166787174dd619e1721d21768b6f32cde`.
- F1 full RF Toolbox build only: exclude promotional QR assets, renderer calls and captions in About. Preserve credit/license text, version, battery diagnostics, Back and the existing RF Toolbox easter egg. No changes to RF, PC Link, measurement, calibration, storage, battery algorithms, linker or other target behavior. Upstream QR source remains in the repository for inherited targets and history.
- Tests: all eight native suites PASS (including a new five-theme About label check); ARM GCC 14.2.1 build PASS, no warnings. Both exact QR byte arrays present in R01 are absent from R02, and the new strict release checker rejects the original promotional image. Two clean builds produce identical binaries.
- ELF: text 159368 B, data 144 B, bss 58544 B. BIN 159512 B (580 B smaller than R01), 4328 B below 163840 B. Stack reservation unchanged at 6848 B (704 B above minimum).
- SHA-256: `5427e47a46731cd2519c7a79a8d4b0d5073c395964a9abbd74665b3396968c3a`.
- [Native regression](r02-native.log), [ARM build](r02-arm.log), [simulated About](../../doc/rf-toolbox/manual/about-v040.png).

### R02 physical release gate — PASS (maintainer report, 2026-12-30)

LU1WBA confirmed completion of the final focused hardware check and the PowerShell Git import on 2026-12-30. The requested checklist covered About V0.4.0 with intact credits/diagnostics and no promotional QR labels; Back, physical buttons and battery indication; and S21 with stored calibration and PC Link exit followed by standalone measurement without reboot. The maintainer reported completion, not individual quantitative measurement logs; no additional independent exact-image HW3.1 acceptance was reported.

**Publication authorization:** the R02 binary above is the stable v0.4.0 image. Distribute the exact 159512-byte update.bin with SHA-256 5427e47a46731cd2519c7a79a8d4b0d5073c395964a9abbd74665b3396968c3a. No firmware is rebuilt or modified in this documentation-only publication step. Preserve prior tags, releases and original bootloader. Functional validation only; no metrological certification.
