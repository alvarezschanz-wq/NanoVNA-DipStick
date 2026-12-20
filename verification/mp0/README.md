# MP0 observed H4 fingerprints (BAT4 baseline; not a new golden)

The source was checked out at `ca4858bd73fa0463c4e2cf40297f664d99cad341`.
The official `tools/sim/h4_golden.txt` had 72 fingerprints and five discrepancies
on both RC4 and BAT4 during MP0. No new golden was approved. Using the same
BAT4 source and MP0 GCC native 14.2.0, the simulator was rerun in a scratch
directory on 2026-12-20 with `--update <external-output>` to record its
observed fingerprints, without editing the official golden. The functional
simulator reported zero failures.

| Screen | Official fingerprint | MP0 observed fingerprint |
|---|---|---|
| 02_check_starter | 1e0f39a4b09ecda8 | 70e647ff04cea2bc |
| 03_cal_setup | c41079354d8bed77 | 7d44e95d968bf55e |
| 37_menu_advanced_row | 0318ebe659f5b3d7 | edea398634455072 |
| 54_help_0 | 9b568f6adc3ff10f | ee2fcfd7358c5045 |
| 63_help_18 | 02aac4ce255f08fd | 8cef16e8e9ac9ed9 |

The MP1 regression check requires all 72 observed fingerprints to remain
unchanged, and explicitly reports the five official differences as
KNOWN_BASELINE_FAIL; it does not call the H4 golden passing. A change within
even one of the five known screens fails this check. Any deliberate correction
requires review, not blindly regenerating these fixtures. This is a temporary
baseline policy for investigation, not validation of H4 hardware or its image.
