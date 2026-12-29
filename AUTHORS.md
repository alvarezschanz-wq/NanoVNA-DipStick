# Credits and attribution

RF Toolbox is a fork of [HamRadioDude/NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick), based on tag `f-0.1` (commit `e69af70724b7abc4de6ca1adeb8793e85fff44a9`). The original project builds on [NanoVNA-D](https://github.com/DiSlord/NanoVNA-D) by DiSlord and [NanoVNA](https://github.com/ttrftech/NanoVNA) by edy555. Many other contributors are recorded in the upstream history and per-file notices; this list is not exhaustive.

RF Toolbox adaptation and hardware validation: Leonardo (LU1WBA, Argentina; GitHub: alvarezschanz-wq). Implementation, test design and documentation were developed with ChatGPT assistance. This is an independent fork, not an official upstream release or endorsement.

The RF Toolbox changes were developed in December 2026 and cover F1 vector S21, USB CDC/PC Link, universal filter analysis, TDR and associated UI, tests and documentation. Existing copyright and license notices are retained. The project is distributed under the original GPL v3 [LICENSE](LICENSE). Bundled components retain their own applicable notices and licenses. The upstream history is preserved in Git; see the historical [README](README-UPSTREAM.md) for context.

N2EME: independent RC1 S21 and RAW PC Link validation, investigation of host calibration issue and Windows/USB validation of a local Saver patch ([#866](https://github.com/NanoVNA-Saver/nanovna-saver/issues/866)). Thanks for the detailed report and tests.

UI refinement references: the upstream H4 [DT-1.17](https://github.com/HamRadioDude/NanoVNA-DipStick/releases/tag/DT-1.17) and [DT-2.0-test6](https://github.com/HamRadioDude/NanoVNA-DipStick/releases/tag/DT-2.0-test6) community work inspired clearer calibration status and navigation recovery. Thanks to HamRadioDude, KJ5HST, TrashHauler and the upstream testers and contributors. F1 implementations are independently adapted; global units and lossless font repacking are RF Toolbox changes.

BAT4 independent HW3.1 battery validation: abochkoff ([issue #2](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues/2)) and Flying-Pit / DG3VG ([issue #3](https://github.com/alvarezschanz-wq/NanoVNA-DipStick/issues/3)). Thank you for the battery diagnostics, charging and button checks. Their reports concern BAT4, not the integrated v0.4.0 binary.
