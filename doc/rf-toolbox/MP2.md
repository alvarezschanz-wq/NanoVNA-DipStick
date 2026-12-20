# MP2 — NanoVNA-F V3 (F3), experimental
Base: `mp1-f1-validated` → 3ad207089be9b7767d368d8fed7beb9286e58bb2.
F1 MP1 physically validated by maintainer on 2026-12-20.
Continue on `experimental/multiplatform` only, no merge into stable.

## MP2a — isolated port correction

Reference: Dude Tested, upstream commit
[fae7283099375adb0a82a35c742ed80d4a9ea947](https://github.com/HamRadioDude/NanoVNA-DipStick/commit/fae7283099375adb0a82a35c742ed80d4a9ea947)
(issue #53). The port's first mixer uses high-side injection and the reported
V3 complex reflection was mirrored, swapping inductive and capacitive
reactance. The upstream fix conjugates only corrected S11 after SOL.
Apply this small correction in the actual shared sweep, guarded by
`DT_FV3`. No F2 Rev.C change in MP2, despite a similar upstream correction;
that is a different port and will be tested in MP3. No merge of upstream UI.
No change to source driver, PLL register programming, acquisition timing,
pins, Flash/bootloader/slot/config layout, or calibration equations.
Existing RAW/legacy SOL terms remain in the receiver convention. Compatibility
with previously saved V3 calibrations is expected from unchanged layout and
RAW convention, not proven on this hardware. Neither this source correction
nor synthetic tests prove that every F3 hardware variant is mirrored.

The variant build is `V0.3-MP2a` (startup and About). It is an
experimental S11 port, NOT the full RF Toolbox. Do not enable S21, Filter
Check, TDR Analyzer or PC Link yet. Existing Cable Check/Coax Test are
legacy S11 tools; do not treat their outputs as validated.

## Tests and constraints

`python3 tools/mp/test_fv3_s11.py` compiles the production sweep,
grid, SOL correction, and interpolation functions from `dipstick.c` in
a native harness. It injects synthetic complex readings from a nontrivial
three-term model and checks RAW, corrected S11, R/X orientation, exact and
interpolated calibration grids and untouched calibration arrays on F3,
F2D, F2C, F1. It emulates no register, receiver, or flash. Test
convention for non-F3 is the existing software behavior, not a claim
that their physical phase is correct.

`tools/mp/test_fv3_image.py` rejects wrong vectors, missing identity and
oversize images; `tools/pc/check_fv3_mp2a_image.py` checks the actual
F3 BIN against the inherited linker contract (application 0x08010000
to 0x0803C000 exclusive; 176 KiB; MSP 0x20018000). The built-in updater,
hardware revisions, and stock rollback still require physical confirmation.
The matrix also runs existing UI and eight synthesizer command tests.
H4 known failures remain visible and its image remains reference-only.

The F3 MAX-type nominal frequency is rounded to 10 kHz in the
driver and the legacy S11/calibration UI still uses nominal grids. In
particular, cross-grid interpolation on MAX can be incorrect. MP2b must
propagate effective frequencies, reject unusable/repeated/nonuniform grids
where appropriate, propagate RF errors and prevent incomplete synchronous
SOL/results from being consumed. MP2a does not alter these legacy paths.
Use exact 10 kHz multiples for initial MAX spot comparisons and record
the actual range/points; do not infer accuracy across the complete band.
Calibration and startup may write DipStick settings in the inherited
settings area; stock recovery can overwrite those settings. User must have
the factory firmware for the exact unit/revision and backup existing
calibrations/configuration as appropriate. The image alone does not prove
an ability to recover. No flashing different models, full flash erase,
generic DFU, or an older unconfirmed stock loader.

## Physical gate before MP2b

Tester needs exact V3 Rev.D, stock App/bootloader version, working factory
recovery through existing U-disk updater and appropriate backups. Confirm
whether previously ran upstream V0.2/V0.3. If exact stock backup/recovery
is missing, do not install yet. Obtain About LCD ID and photo of MAX/LMX
startup identification. Then: boot/cold restarts, display/touch/three keys,
battery, SLOT persistence using a new slot; OPEN/SHORT/LOAD and known
inductor/capacitor or open/short coax stub below its first resonance,
on a suitable frequency grid, with stock/known instrument comparison.
For ideal standards 50 ohm → Γ≈0, OPEN≈+1, SHORT≈−1; known capacitive X<0
and inductive X>0; real standards/cables have parasitics and finite delay.
Use trace sign/magnitude, not just SWR (conjugation leaves SWR unchanged).
Record frequency, known component, calibration slot/grid and S11/R/X.
Stop on a source/ADC error, unexpected reboot, or implausible readings.
No precision measurements until the effective grid and failure propagation
are explicitly verified.

Further gates: MP2b effective grid/valid SOL/freshness; MP2c TDR only when
physically justified; MP2d S21 with correct path selection/phase and
tracking; MP2e Filter Check; MP2f USB/PC Link; MP2g F3/F1 regression.

## MP2 — local RF Toolbox candidate (V0.4-MP2)

The single F3 candidate now enables forward vector S21, separate ISO/THRU,
Filter Check (AUTO/LPF/HPF/BPF/BRF, all pages), and graphic TDR including
wide SOL and zoom. S11 uses the corrected phase convention, effective
programmed frequency grid, and an atomic staging buffer. An interrupted
or failed acquisition does not publish a completed trace; a failed SOL
acquisition cannot be ignored or written. Other boards do not acquire
these features through the board macro alone.

RF switch and gain strategy adapted from Dude Tested upstream
[4921aa9](https://github.com/HamRadioDude/NanoVNA-DipStick/commit/4921aa9fd8844f48542534a128cc3babe7ffa5d5)
and [12ca494](https://github.com/HamRadioDude/NanoVNA-DipStick/commit/12ca494ac21a6ca04be69b7816a3f58e538c5501)
([issue #296](https://github.com/HamRadioDude/NanoVNA-DipStick/issues/296)).
Reference, bridge, transmission are taken at a common gain; clipping in
any path reduces gain. Receiver is returned to reflection. The earlier
upstream test on a unit reported inaccurate attenuator loss; the gain
change is the proposed fix, not proof that this build is accurate.
Weak transmission is limited by the highest-level path, so deep stopband
measurements may be optimistic. Do not treat the mathematical display
floor as an instrument dynamic range. All calibration terms remain in
raw receiver coordinates; conjugation follows correction.

MAX: 10 kHz commanded steps, including the low band. S21 and Filter Check
require an exact uniform grid (start/stop and step in 10 kHz increments);
LMX requires uniform integer Hz step. ISO/THRU is valid on its exact grid
only; recall range or recalibrate after any range/point change. RAW phase
remains in receiver coordinates. S11 interpolation uses effective
frequency knots of the saved SOL; repeated calibration points are
rejected. Very narrow MAX spans have limited practical resolution,
especially for ordinary S11 graphs; this is not a 1 Hz MAX instrument.
For TDR use freshly made exact HF, VHF/UHF or wide SOL grids. MAX HF
uses 119 points (250 kHz step), VHF 201, wide 126 (10.04 MHz step).
No TDR with a legacy nonuniform MAX SOL. Wide SOL is experimental and
shares slot 4 (zero-based) with the band-specific SOL; replacement requires
confirmation. Calibration data layout, stock settings boundary and
bootloader offsets unchanged. F3 S21 trailer uses distinct magic from F1.
Preservation is verified in simulated flash, not a guarantee against power
loss during erase/write.

No USB PC Link or NanoVNA-Saver support in this candidate: the F3
transport is still unknown/omitted in upstream; F1's STM32-specific USB
cannot be enabled just because UI uses shared macros. Stock update drive
is the bootloader and is not proof of USB CDC from the application.
No F2/H4 features enabled. No claim of physical F3 validation.

F3 only: application/UI compiled with -Os, RF and hardware retain -O2.
No linker enlargement or relocation of calibration/settings. Test both
MAX and LMX hardware variants before declaring platform support.
