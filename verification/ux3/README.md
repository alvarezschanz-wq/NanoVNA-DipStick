# UX3 — Interface consistency

Base: exact UX2 ZIP (verified against its included publication-files.sha256 before edits); maintainer hardware result in ../ux2/hardware-maintainer.md. Source changes are restricted to F1 menu routing/labels, display of units, volatile Coax Test length, version and help, image identity and native tests. No change to stored config layout, SOL slot allocation, drivers, RF equations, TDR transforms, USB protocol, fonts, linker or bootloader.

The existing DT_FLAG_METRES (0x20) is the sole persistent unit preference; no migration and no change of default. Settings saves once per explicit change, no calibration writes. Coax Test F1 holds physical length in a signed 32-bit count of 10 um (0.1 m = 10000, 0.1 ft = 3048); no unit-toggle quantization or overflow in the bounded range 0..99990000. The maximum is now physical 999.9 m also when shown in feet. Extra display decimals are used for converted small lengths so a nonzero length does not round to zero. Other targets keep their prior length representation and controls. Cable Check retains its explicitly labeled secondary equivalent length. TDR conversion is solely in the renderer; marker, range, resolution, snapshot and zoom bounds remain SI.

Native GCC with UBSan: font pack, S21, USB, filter, TDR and navigation pass. Navigation additionally passes with HOST_NAV_OPT=-Oz and TDR=0. Added tests exercise actual input dispatcher and text primitives, existing config flag and save count, menu ordering, cable table, exact length steps, round-trip physical length, repeated switching, no SOL writes, all themes and max length layout, full and zoom TDR axes and resolution conversion. Synthetic screenshot data illustrates UI, not accuracy. ARM GCC not available in this environment; full ARM link and real instrument checks remain pending.

See [historical compile and hardware procedures](procedure.es.md). This is experimental, not RC3 or a stable release. No publication actions were performed.

## Subsequent hardware report

All checks passed per maintainer: [record](hardware-maintainer.md). Earlier pending statements describe the preparation-time state.
