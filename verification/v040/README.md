# v0.4.0 — exact integrated release candidate (R01)

Scope: original NanoVNA-F v1, STM32F103VE, including tested original-F hardware revisions. No NanoVNA-F V2/V3, H/H4, or multiplatform branch is included. The release identity is already V0.4.0 so the exact accepted binary can be published without a firmware rebuild; R01 is the integration test label, not a public tag.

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

## Final physical acceptance — pending

Test the exact hash above. Keep verified RC5/BAT4 for rollback; only install update.bin via the normal original-F update-drive procedure, stable power, no update.all or Flash erase.

1. Boot without USB and verify About V0.4.0, plausible BAT RAW/divider and all three buttons. Check the battery percentage and diagnostics after 60 s.
2. Charge/connect USB and disconnect; wait 45–60 s for normal smoothing. Navigate and verify percentage is coherent; no reset or lost configuration.
3. Reuse the stored local SOL/S21 calibrations. Check S11 antenna/load, S21 CW filter, Filter Check and TDR with a known cable.
4. Enter PC Link, measure using DipDesk or Saver, stop acquisition and disconnect, unplug and press the middle key. Without rebooting, repeat standalone S21 and Filter Check; verify consistent results and retained calibrations.
5. Repeat PC Link twice (include cable unplug while a session is open if convenient). Power-cycle and confirm calibration persistence. Record failures exactly; keep the candidate unpublished if any regression occurs.
6. If an HW3.1 tester is available, request the same image (especially battery, charging and keys). Until such a report arrives, distinguish standalone BAT4 HW3.1 acceptance from exact v0.4.0 HW3.1 acceptance.

After the maintainer confirms the exact image: record date, hardware revision, checks and status in this file, then publish v0.4.0 against this merge (or a descendant changing documentation only). Do not rebuild or replace the tested binary. Keep RC5, BAT4 and earlier releases and tags as historical rollback points. No metrological certification or untested model support is implied.
