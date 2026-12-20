#!/usr/bin/env python3
"""Compile production Rev.D routing and ratios; synthetic ADC (no hardware test)."""
from pathlib import Path
import os, subprocess, tempfile
root=Path(__file__).resolve().parents[2]
src=(root/"NANOVNA_F_V2/rf.c").read_text()
switch=src[src.index("enum { SW_REF, SW_DUT, SW_AUX }"):src.index("static void sw_source(")]
measure=src[src.index("int rf_measure_s11("):src.index("float rf_level_db(")]
with tempfile.TemporaryDirectory() as t:
    path=Path(t)
    (path/"receiver.inc").write_text(switch+measure)
    exe=path/"test"
    subprocess.run([os.environ.get("HOSTCC","gcc"),"-std=c11","-O1","-Wall","-Wextra","-Werror",
        "-fsanitize=undefined","-fno-sanitize-recover=undefined","-DDT_FV2D_TOOLBOX","-DDT_FV2","-I",t,
        str(root/"tools/sim/fv2d_receiver_test.c"),"-lm","-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
