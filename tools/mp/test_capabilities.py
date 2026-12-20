#!/usr/bin/env python3
"""Compile capability profiles in isolation, including independent chart sizing."""
from pathlib import Path
import os
import subprocess
ROOT = Path(__file__).resolve().parents[2]
# vector S21, S21 UI, filter UI, TDR UI, PC Link, USB CDC, S21 storage, chart points
cases = {
    "F1-full": ("DT_F1 DT_FV2 DT_FV2_REVC DT_F1_S21 DT_F1_USB DT_F1_FILTER DT_F1_TDR", (1,1,1,1,1,1,1,201)),
    "F1-base": ("DT_F1 DT_FV2 DT_FV2_REVC", (0,0,0,0,0,0,0,101)),
    "F1-TDR-chart-only": ("DT_F1 DT_F1_TDR", (0,0,0,1,0,0,0,201)),
    "F1-USB-transport-only": ("DT_F1 DT_F1_USB", (0,0,0,0,0,1,0,101)),
    "F1-filter-without-S21": ("DT_F1 DT_F1_FILTER", (0,0,0,0,0,0,0,101)),
    "FV2D-Toolbox": ("DT_FV2 DT_FV2D_TOOLBOX", (1,1,1,1,1,1,1,201)),
    "FV2D": ("DT_FV2", (0,0,0,0,0,0,0,101)),
    "FV2C": ("DT_FV2 DT_FV2_REVC", (0,0,0,0,0,0,0,101)),
    "FV3": ("DT_FV2 DT_FV3", (0,0,0,0,0,0,0,101)),
    "FV3-Toolbox": ("DT_FV2 DT_FV3 DT_FV3_TOOLBOX", (1,1,1,1,0,0,1,201)),
    "H4": ("NANOVNA_F303", (1,0,0,0,0,1,0,101)),
}
names = ("S21_VECTOR","TOOLBOX_S21","FILTER_UI","TDR_UI","PC_LINK","USB_CDC","S21_STORAGE","CHART_POINTS")
for name, (defs, values) in cases.items():
    source = '#include "vna_modules/rf_toolbox/rf_contract.h"\n'
    source += '\n'.join(f'_Static_assert(RF_CAP_{cap}=={value}, "{cap}");' for cap,value in zip(names,values))
    source += '\n_Static_assert(RF_CAP_S11 && RF_CAP_S11_STORAGE, "S11");\n'
    lo,hi = (600,2700000000) if name=="H4" else (50000,1300000000) if name.startswith("F1") else (50000,3000000000)
    source += f'_Static_assert(RF_TARGET_MIN_HZ=={lo}u && RF_TARGET_MAX_HZ=={hi}u, "range");\n'
    subprocess.run([os.environ.get("HOSTCC","gcc"), "-std=c11", "-Werror", "-Wall",
                    "-I",str(ROOT),*[f"-D{x}" for x in defs.split()],
                    "-x","c","-fsyntax-only","-"], input=source, text=True, check=True)
    print(f"PASS capability profile {name}")
