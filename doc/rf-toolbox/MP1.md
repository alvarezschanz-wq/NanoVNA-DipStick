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
The current F1 image marker gate is BAT4-specific; deliberate version changes
require reviewing that gate. Use `--ref <commit>` to repeat a baseline.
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
The next stage will introduce capability guards and effective frequency
contracts only after review and F1 validation.
