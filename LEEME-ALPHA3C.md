# DipStick-F V0.4-RFa3c — TDR saved SOL selection

Base: alpha3b-COMPLETO, tested by Leonardo on the NanoVNA-F. Actual alpha3b BIN: 161204 B; _ebss=0x2000dea0, _estack=0x20010000. Flash headroom 2636 B, RAM above required 6 KiB stack 2400 B.

## Change
STANDARD and HIGH RES select verified saved VHF/UHF SOL (preset slot 1); LONG RANGE selects HF ALL SOL (slot 0). The selected preset must match its original endpoints and have complete SOL flags, a valid record and supported point count. HIGH/LONG use the exact uniform stored grid; STANDARD uses the existing 45–269 MHz/201-point interpolated sweep. Saved SOL row identifies the required record or missing/incompatible state. Calibration remains an explicit operation in the original Calibrate wizard. No automatic Flash save/erase or fallback to an unrelated range.

Capture renders the busy page first, then borrows the existing SPI drawing buffer to save the entire current properties record in RAM. The verified slot is copied into active RAM, the original synchronous S11 sweep is executed without input polling, and the original RAM record is restored byte for byte even on sweep failure, before any drawing or DFT calculation. No extra static calibration buffer. The TDR snapshot is not analyzed as an ordinary S11 trace. All RF drivers, USB, PC RF adapter, calibration storage and mathematical modules remain unchanged. This addresses active-calibration selection, not a demonstrated physical Flash corruption defect.

## Build and test
```
make -C NANOVNA_F clean
make -C NANOVNA_F test-tdr test-filter test-s21 test-usb test-navigation
make -C NANOVNA_F prepare-update
```
Use only `NANOVNA_F/build/flash-alpha3c/update.bin` if all checks pass. 160 KiB bootloader limit, 6 KiB minimum stack. ARM linker and physical validation are pending (no ARM GCC installed in this environment). Native simulator checks both presets saved at once, selection independently of active RAM, entire RAM restore, failed sweep, missing/wrong/starter slot, 101-point saved grid, no calibration saves and unchanged mock records. It does not emulate real Flash endurance or interruptions to hardware programming.

## Hardware acceptance
1. Before recalibration, inspect Saved SOL for each profile. If a record is missing, check the original Antenna Check band selection for that range. Calibrate only a genuinely missing preset, using the normal wizard, and verify success. Do not erase/reset all slots.
2. With both presets saved, cycle STANDARD/HIGH RES/LONG RANGE/STANDARD and capture in each. No recalibration or antenna-band selection should be necessary. Repeat after power cycle.
3. Verify HF and VHF Antenna Check, Filter Check, S21 and PC Link with NanoVNA Saver. If a calibration disappears, record which profile and whether it is also absent in the original Antenna Check, and whether power was cycled. Do not immediately rewrite the missing record.
