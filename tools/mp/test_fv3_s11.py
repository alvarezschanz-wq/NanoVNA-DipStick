#!/usr/bin/env python3
"""Run the production F-family sweep + SOL correction against synthetic complex data.

Compile the actual four functions from dipstick.c, without pulling in the ARM
register/Flash driver. This tests the firmware's orientation boundary and old
SOL data, NOT the ADC, PLL, GPIO, Flash or physical calibration. Abort if the
expected function boundaries are missing/ambiguous.
"""
from pathlib import Path
import os
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
src = (ROOT / "NANOVNA_F_V2/dipstick.c").read_text()

def section(start, stop):
    if src.count(start) != 1 or src.count(stop) != 1:
        raise RuntimeError(f"missing/ambiguous boundary {start!r}, {stop!r}")
    a = src.index(start)
    b = src.index(stop)
    if a >= b:
        raise RuntimeError(f"invalid boundary {start!r}")
    return src[a:b]

code = (
    section("#if RF_CAP_ATOMIC_S11\nstatic bool rf_sweep_failed;", "static freq_t getFrequencyStep(void)")
    + section("static void apply_error_term(float d[2]", "// Error terms at f,")
    + section("static void cal_interpolate(freq_t f,", "// One sweep into measured[0].")
    + section("static bool sweep(bool break_on_operation) {", "#if RF_CAP_ATOMIC_S11\nstatic bool dt_sweep_now(")
)

profiles = {
    "F3": ["DT_FV3", "DT_FV2", "DT_FV3_TOOLBOX"],
    "F2-RevD-Toolbox": ["DT_FV2", "DT_FV2D_TOOLBOX"],
    "F2-RevD": ["DT_FV2"],
    "F2-RevC": ["DT_FV2", "DT_FV2_REVC"],
    "F1": ["DT_F1", "DT_FV2", "DT_FV2_REVC", "DT_F1_S21"],
}
with tempfile.TemporaryDirectory(prefix="mp2a-s11-") as t:
    path = Path(t)
    (path / "production_sweep.inc").write_text(code)
    for profile, defs in profiles.items():
        exe = path / profile
        subprocess.run([os.environ.get("HOSTCC", "gcc"), "-std=c11", "-Wall", "-Wextra", "-Werror",
                        "-O1", "-g", "-fsanitize=undefined", "-fno-sanitize-recover=undefined",
                        *[f"-D{d}" for d in defs], "-I", t, "-o", str(exe),
                        str(ROOT / "tools/sim/fv3_s11_test.c"), "-lm"], check=True)
        print(profile, flush=True)
        subprocess.run([str(exe)], check=True)
