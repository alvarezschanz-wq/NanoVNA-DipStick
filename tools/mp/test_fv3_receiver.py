#!/usr/bin/env python3
"""Compile the production V3 switching/gain/ratio code with a synthetic receiver.
No physical validation, no GPIO or ADC register access."""
from pathlib import Path
import subprocess, tempfile, os
root=Path(__file__).resolve().parents[2]
src=(root/"NANOVNA_F_V2/rf_v3.c").read_text()
switch=src[src.index("enum { SW_REF, SW_DUT }"):src.index("/* ---------------- sampling")]
measure=src[src.index("static int measure_set("):src.index("float rf_level_db(")]
with tempfile.TemporaryDirectory() as tmp:
    file=Path(tmp)/"receiver.inc"
    file.write_text(switch+measure)
    exe=Path(tmp)/"test"
    subprocess.run([os.environ.get("HOSTCC","gcc"),"-std=c11","-O1","-Wall","-Wextra","-Werror",
        "-fsanitize=undefined","-fno-sanitize-recover=undefined","-DDT_FV3_TOOLBOX","-DDT_FV3","-I",tmp,
        str(root/"tools/sim/fv3_receiver_test.c"),"-lm","-o",str(exe)],check=True)
    subprocess.run([str(exe)],check=True)
