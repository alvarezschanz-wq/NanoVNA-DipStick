# MP1 — common infrastructure (experimental development only)

Keep `rf-toolbox` (RC4) and `experimental/battery-compat` (BAT4) intact.
The single integration branch is `experimental/multiplatform`. The
`experimental/` ref prefix groups the two experimental branches; it is not
itself a Git branch. Git cannot have a ref called `experimental` and refs
called `experimental/...` simultaneously. The integration branch initially
contains BAT4 so its validated battery work is preserved. Do not create
separate long-lived F2, F3 or H4 branches.

## Local regression matrix (Linux / WSL x86_64)

Install verified xPack ARM GCC 14.2.1-1.1 into an external directory. The
installer pins the upstream archive SHA-256 from MP0. Native GCC, Python 3,
GNU Make, Git, curl and tar are expected to be available.

```sh
tools/mp/install_toolchain.sh "$HOME/opt"
export PATH="$HOME/opt/xpack-arm-none-eabi-gcc-14.2.1-1.1/bin:$PATH"
python3 tools/mp/test_check_target.py
for target in rc4 f1 fv2d fv2c fv3 h4; do
    tools/mp/check_target.py "$target" --out "$HOME/mp1-evidence/$target" --jobs 2 || exit 1
done
```

The checks build a **committed** ref in temporary detached worktrees. The rc4
target always resolves to frozen commit 1f1ccd2c; f1 builds the selected
BAT4-based development commit. For controlled MP0 comparisons with a fixed
H4 display/build version macro, pass `--h4-version v0.4.0-BAT4`.
For reproducible timestamps the runner uses the selected commit timestamp as
`SOURCE_DATE_EPOCH` (UTC). For cross-commit comparisons use the same
`--source-date-epoch`. The MP0 inherited H4 image contains
`Build Time: Dec 19 2026 - 23:06:06` (UTC workspace), so the exact MP0
comparison uses `--source-date-epoch 1797721566`.
The default matrix F1 image marker gate is BAT4-specific; the explicit
physical test build has its own MP1 marker gate. Use `--ref <commit>` to repeat a baseline.
Choose a new/empty evidence directory per target. The outputs are logs, a
linker map and metrics JSON, including image hash, memory budgets and warnings.
No firmware image is published or staged as an installation file.

H4 is explicitly reference-only: the inherited linker does not protect
the factory calibration at 0x08023800. The H4 screenshot policy compares
the exact observed MP0 frame hashes against the official golden without
modifying it. Its five known differences are reported as
`PASS_WITH_KNOWN_H4_GOLDEN_FAIL`, not an all-green H4 validation. Other
differences or functional failures fail the job. See
[MP0 fingerprint record](../../verification/mp0/README.md).
H4's known CMSIS/linker warnings remain visible; unknown warnings fail.
Actual hardware and maximum stack usage remain untested in this stage.

GitHub Actions runs the same six-target checks on RF Toolbox development
branches and relevant PRs. The inherited workflow is left intact (its original
golden check may still fail on PRs until H4 is addressed). No build is a
release candidate solely because it passes. The workflow will first execute
when the commits are published by the maintainer.

## Frozen integrity manifests

The publication manifest in `verification/publication-files.sha256` belongs
to the BAT4 release snapshot. Verify it on that tag, not against this changing
development branch; do not rewrite historical publication checksums.

## MP1b: mathematical kernel

`vna_modules/rf_toolbox/filter_math.h` and
`vna_modules/rf_toolbox/tdr_math.h` are the original BAT4 algorithm headers,
moved byte-for-byte. The old include paths in `NANOVNA_F/` forward to these
files, preserving firmware and existing host tests. The F1 Makefile depends
on the common originals so a common header edit invalidates the application
build. No new object files, storage, flags, drivers, or UI features. No
algorithmic changes (including the nominal uniform frequency grid assumptions).
MP1c and MP1d below add capability guards and RF contracts for the F1
physical validation candidate.

## MP1c: capabilities

`rf_capabilities.h` exposes numeric, compile-time capabilities while the
original board identities and legacy build switches remain the inputs. No
feature flags have been added to the F2/F3/H4 builds; no driver or menu port
is claimed. H4's existing vector S21 and CDC are distinct from Toolbox S21
UI/independent S21 slots and the F1 PC Link protocol.

| Existing build | Native S11 | Native vector S21 | Toolbox S21 / Filter | TDR UI | PC Link | USB CDC | Independent Toolbox S21 record | Chart points |
|---|---|---|---|---|---|---|---|---|
| F1 full BAT4 | yes | yes | yes | yes | yes | yes | yes | 201 |
| F2 Rev.D | yes | no | no | no | no | no | no | 101 |
| F2 Rev.C | yes | no | no | no | no | no | no | 101 |
| F3 | yes | no | no | no | no | no | no | 101 |
| H4 | yes | yes | no | no | no | yes | no | 101 |

These are compiled software capabilities, not validated hardware claims.
All builds retain their existing S11 storage; H4 still has the known unsafe
application/calibration overlap. Chart size is derived from S21 **or** TDR,
not board identity. The stand-alone TDR guard test is a header/size test,
not a promised separately installable TDR-only F1 build. Legacy nested
Makefile feature switches are intentionally retained. PC Link requires
transport and Toolbox S21. No change to the on-flash structure/layout.

## MP1d: RF boundary and data validity

- `rf_contract.h`: nominal F1 50 kHz–1.3 GHz, F2/F3 50 kHz–3 GHz,
  H4 600 Hz–2.7 GHz (existing software limits; analog performance is not
  asserted). Common F-family integer grids use the same inclusive floor
  formula (legacy S11 implementation retained for reproducible code
  generation). H4 intentionally retains its distinct rounded grid. Local
  F-family points 21–201, PC Link F1 2–201 including endpoints. No
  artificial 1 Hz synthesizer resolution guarantee.
- V3/MAX command rounds to nearest 10 kHz, including the low band; V3/LMX
  is unchanged at this interface. The driver now calls the same pure
  quantization helper. A testable effective-grid uniformity helper rejects
  duplicate/nonuniform values; it is **not** yet connected to V3 UI or
  calibration. Verify lock, phase orientation, settling, and effective
  grid physically before enabling precision features on a new target.
- Raw S11/S21 complex DUT/reference data are independent from correction
  and acquisition status. A completed measurement requires finite samples;
  a failed scan must never become a new result. The F1 S21 scan now rejects
  nonfinite RAW samples even if the driver returns success. Its existing
  scratch/commit logic discards the partial sweep and prevents calibration
  progression/Flash writes. Tests inject a nonfinite point after valid
  samples, then verify both rejection and recovery. PC Link already rejects
  failure and nonfinite samples; protocol strings and transport unchanged.
- F1 S21 correction is generic; interpolation receives the hardware
  discontinuity list from the F1 wrapper (270/540/810 MHz). Exact endpoints,
  integer rounding and correction equations unchanged. No assumptions
  about new boards' discontinuity lists. TDR retains exact SOL grid
  validation and uses the common positive uniform step check.
- Scope limit: ordinary legacy S11 acquisition (including synchronous
  `dt_sweep_now` and `cal_collect`) has not been rewritten. Some callers
  still ignore failure status; F2/F3/H4 require explicit propagation and
  calibrated phase/grid tests in their own port stages. This is not a
  certification of failure atomicity across the existing application.
  No physical testing has been performed by the build runner.

Native `make -C NANOVNA_F test-rf-contract` verifies feature profiles,
limits, integer grid, V3 quantization/uniformity, finite data and interpolation
with and without a target boundary. It runs within the F1 matrix job.

## F1 physical validation build (not a release)

The default F1 build retains the BAT4 strings for controlled image regression.
For a uniquely identifiable full-feature candidate, explicitly run:

```sh
make -C NANOVNA_F MP1_TEST=1 prepare-update
```

It stages `NANOVNA_F/build/flash-mp1/update.bin` plus SHA-256, and requires
all four legacy F1 feature switches. About/startup show `V0.4-MP1`. The only
additional compile switch selects these labels; the RF implementation and
memory limits are the same. Never use this image on F2/F3/H4. Keep the exact
known-working F1 BAT4/RC4 package and calibration/settings backups (if available)
before using the original bootloader. Do not publish a release or merge on
compile success alone: the maintainer must perform F1 bench regression.
