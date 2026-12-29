# BAT4 — experimental battery compatibility test

> Historical BAT4 standalone instructions, retained for traceability; not the current release instructions. See [v0.4.0 integration](../v040/README.md).

**For the original NanoVNA-F v1 (STM32F103VE) only.** Independent experimental build based on RC4; RC4 remains the recommended general release. BAT4 is intended for [issue #2](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues/2). It is not for NanoVNA-F V2/V3, H or H4.

BAT4 detects the candidate battery divider (x2 or x11.1) at startup, then uses the detected factor for subsequent measurements. A weak PA15 pull-up is attempted only under the low-signal startup condition; no push-pull drive is forced. An EMA smooths the percentage display. About shows BAT RAW (unfiltered mV), the selected divider, PA15 state, PC0, VDDA, ADC and REF. A genuine invalid conversion is displayed as --%. This is a voltage-based estimate, not a calibrated state-of-charge instrument.

The maintainer tested BAT4 successfully on his unit. Compatibility with the reporter's HW3.1 remains unconfirmed. The exact tested image and resource figures are recorded in [final-image.md](final-image.md).

## Instructions for the volunteer tester

1. Keep a verified copy of the previous working firmware (stock v1.0.5 for HW2.3/HW3.1 in the reporter's case). Use the known stock update-drive procedure, stable power, and only the supplied BAT4 update.bin. Verify SHA-256 before installing. Do not erase or modify the bootloader, use update.all, or flash another model.
2. Start without USB. Open Settings -> About and wait about 60 seconds; record the percentage and take a photo of the three battery diagnostic lines.
3. Connect USB charging, wait about 60 seconds, and take another About photo. Disconnect and verify the percentage settles gradually; the scale is approximate, not a charging indicator.
4. Check navigation using all three physical buttons and your normal measurement functions. If there is any problem, report it and restore the previous working firmware as needed.
5. Post your findings in issue #2. Include screenshots with and without USB, whether the indicator is stable and whether normal measurements work. If BAT RAW is unavailable or the divider remains unknown, please share the displayed diagnostics rather than changing hardware.

Source build: [BUILD.md](../../BUILD.md). Spanish notes: [LEEME-BAT4.md](LEEME-BAT4.md).
