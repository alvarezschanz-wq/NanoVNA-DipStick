# UI refinement experiment 2 — Measurement Confidence

Base: exact UX1 source snapshot. Maintainer reports all nine hardware checks PASS for UX1: 157856/140/58464 text/data/bss, update.bin 157996 bytes (5844 free), _ebss 0x2000e4f0, _estack 0x20010000, 6928 bytes available for stack. No UX1 binary hash or measured maximum stack depth supplied. RC3 release remains unchanged.

## Scope

- Antenna Check and Tune Mode show uncalibrated and starter readings in muted color, with NO CAL or STARTER instead of verdicts GOOD/OK/HIGH/FLAT, ratings, trim advice or inferred no-load status. Calibrated presentation is retained.
- Tune Mode clears APPLY when there is no matching saved SOL; a covered frequency reloads its calibration. No RF equation, driver or storage format changes. This is a control-state fix, not a modification to the SOL math.
- Calibration setup colors exact saved SOL ranges (green for valid non-starter, warning for missing or starter) and status banner follows the selected row. Band list displays the calibration actually preferred for its view, BAND ONLY for a matching dedicated slot. Existing slot 4 ULTRA conflict guard retained; no allocation or calibration ranking changes.
- Cancelling SOL wizard restores the preceding sweep grid and the saved SOL whose first three error-term arrays and metadata match the prior active SOL. If no matching saved record exists or reload fails, correction stays disabled. No Flash writes on cancel. Stale analyzer result invalidated; returning to Antenna Check reloads the selected band's sweep. BACK on main menu with no band enters the group selector.
- RLE font optimization remains identical to UX1. No changes to PC Link, TDR, S21, Filter Check engines or linker. No new dynamic range limits. Global units and menu renaming deferred to UX3. This is not a comprehensive validity audit of every derived reading or extrapolated band edge.

## Native validation

GCC native + UBSan: test-fonts, test-s21, test-usb, test-filter, test-tdr and test-navigation all pass. Navigation also passes with HOST_NAV_OPT=-Oz and TDR=0. Added test assertions inspect real text primitives and theme colors across all five themes and both S11 screens; verify cancellation (saved SOL, original grid, no saved SOL, missing checkpoint slot, touch BACK), correct preset/banner states, dedicated band label, menu navigation, Tune calibration transitions and absence of extra Flash writes. Preview is a simulator with illustrative 1.42 readings, not a physical result. ARM GCC unavailable here: full link, actual memory usage and physical validation of UX2 pending.

## Hardware checklist

1. Verify image identity V0.4-UX2, size <=163840, stack reserve >=6144. Keep known-good UX1 and RC3 binaries.
2. With normal SOL active on a known band, enter a different calibration wizard, perform OPEN only (do not finish the calibration), press BACK, return to Antenna Check. Confirm calibration and sweep restored, and saved calibration unchanged. Repeat cancellation before acquisition and after SHORT if desired.
3. Calibrate setup: select saved and missing presets; banner/row states match the actual records. Existing ULTRA/This band replacement confirmation still works; cancel the confirmation rather than overwrite existing calibration.
4. Tune Mode: select a covered frequency, then one with no covering SOL (e.g. 42 MHz if HF/VHF are the only covering slots and neither covers 42 MHz), then return. Verify NO CAL (gray, no verdict), CAL OK when covered. If all ranges covered, do not erase calibration to force this test; use simulator evidence. STARTER only if a starter exists; do not create one on F1 just for a test.
5. Check Antenna Check and Tune with known load and calibrated band; ratings/trim normal. Confirm all themes legible. Back from main menu without a band only if naturally available; don't reset unit to force it.
6. Regression S11, S21, USB PC Link, Filter Check, TDR zoom and stored calibration persistence. Do not publish UX2 as a Release yet.

## Subsequent hardware report

All checks passed per maintainer: [record](hardware-maintainer.md). Earlier pending statements describe the preparation-time state.
