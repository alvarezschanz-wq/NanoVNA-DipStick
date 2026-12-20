#!/usr/bin/env python3
"""Build/test a committed ref in an isolated worktree. No instrument I/O or firmware publication."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
BAT4 = "ca4858bd73fa0463c4e2cf40297f664d99cad341"
RC4 = "1f1ccd2c96ab7e30c9fa7a875a80a8f32fa4f283"
F1_TESTS = ["test-fonts", "test-tdr", "test-filter", "test-s21", "test-usb", "test-navigation"]
TARGETS = {
    # Maximum application Flash, RAM criterion, minimum static stack (when established).
    "rc4": (163840, 65536, 6144),
    "f1": (163840, 65536, 6144),
    "fv2d": (229376, 98304, 0),
    "fv2c": (180224, 65536, 6144),
    "fv3": (180224, 98304, 0),
    "h4": (186368, 32768, None),
}
KNOWN_H4 = {"02_check_starter", "03_cal_setup", "37_menu_advanced_row",
            "54_help_0", "63_help_18"}


def output(*args, cwd=ROOT):
    return subprocess.check_output(args, cwd=cwd, text=True).strip()


def run(cmd, cwd, log, env=None):
    with log.open("w") as f:
        f.write("$ " + " ".join(map(str, cmd)) + "\n")
        f.flush()
        result = subprocess.run(list(map(str, cmd)), cwd=cwd, stdout=f,
                                stderr=subprocess.STDOUT, env=env)
    if result.returncode:
        print(log.read_text(errors="replace")[-4000:], file=sys.stderr)
        raise RuntimeError(f"exit {result.returncode}: {log.name}")
    print(f"PASS {log.name}", flush=True)


def single(directory, pattern):
    files = list(directory.glob(pattern))
    if len(files) != 1:
        raise RuntimeError(f"expected one {pattern}, found {files}")
    return files[0]


def symbols(elf):
    return {fields[2]: int(fields[0], 16)
            for line in output("arm-none-eabi-nm", "-n", str(elf)).splitlines()
            if len(fields := line.split()) == 3 and re.fullmatch(r"[0-9a-fA-F]+", fields[0])}


def fingerprints(path):
    result = {}
    for line in path.read_text().splitlines():
        name, value = line.split()
        if name in result or not re.fullmatch(r"[0-9a-f]{16}", value):
            raise RuntimeError(f"invalid fingerprint: {line}")
        result[name] = value
    return result


def compare_h4(source, evidence, metrics):
    # Run --update only to an external observation file, NEVER alter tracked golden.
    got = fingerprints(evidence / "h4-observed.txt")
    golden = fingerprints(source / "tools/sim/h4_golden.txt")
    baseline = fingerprints(ROOT / "verification/mp0/h4-bat4-observed.txt")
    if len(got) != 72 or set(got) != set(golden) or set(got) != set(baseline):
        raise RuntimeError("H4 screenshot count/names changed")
    upstream_diff = {k for k in got if got[k] != golden[k]}
    baseline_diff = {k for k in got if got[k] != baseline[k]}
    metrics["h4_golden"] = {"official_different": sorted(upstream_diff),
                            "mp0_different": sorted(baseline_diff), "count": len(got)}
    if upstream_diff or baseline_diff:
        if upstream_diff != KNOWN_H4 or baseline_diff:
            raise RuntimeError(f"H4 fingerprints changed: official={sorted(upstream_diff)}, MP0={sorted(baseline_diff)}")
        print("KNOWN BASELINE FAIL: H4 official golden 5/72; exact MP0 fingerprints 72/72 unchanged")
        metrics["h4_golden"]["status"] = "KNOWN_BASELINE_FAIL"
    else:
        metrics["h4_golden"]["status"] = "PASS"


def build_and_test(target, source, evidence, jobs, metrics, h4_version):
    env = dict(os.environ, ASAN_OPTIONS="detect_leaks=0")
    # Full build from the fresh checkout; never run prepare-update/flash/dfu.
    if target in ("rc4", "f1"):
        directory = source / "NANOVNA_F"
        run(["make", "-C", directory, "dipstick"], source, evidence / "arm.log")
        build = directory / "build"
        image = single(build, "*.bin")
        run([sys.executable, source / "tools/pc/check_f1_image.py", image,
             "--toolbox", "--tdr", *(["--bat4"] if target == "f1" else [])],
            source, evidence / "image-check.log")
    elif target.startswith("fv"):
        directory = source / "NANOVNA_F_V2"
        variant = {"fv2d": [], "fv2c": ["REVC=1"], "fv3": ["V3=1"]}[target]
        run(["make", "-C", directory, *variant,
             "LDFLAGS=-T $(LD) -nostartfiles -Wl,--gc-sections,-Map,build/base.map -specs=nano.specs -specs=nosys.specs"],
            source, evidence / "arm.log")
        build = directory / "build"
        image = single(build, "*.bin")
    else:
        options = [f"VERSION={h4_version}"] if h4_version else []
        run(["make", f"-j{jobs}", "TARGET=F303", *options],
            source, evidence / "arm.log")
        build = source / "build"
        image = build / "H4.bin"

    elf = single(build, "*.elf")
    shutil.copyfile(single(build, "*.map"), evidence / "firmware.map")
    sizes = output("arm-none-eabi-size", str(elf)).splitlines()[-1].split()
    sym = symbols(elf)
    flash_limit, ram_limit, min_stack = TARGETS[target]
    ram_fixed = sym["__heap_base__" if target == "h4" else "_ebss"] - 0x20000000
    if target != "h4" and sym["_estack"] != 0x20000000 + ram_limit:
        raise RuntimeError("stack top differs from established RAM layout")
    n = image.stat().st_size
    warnings = [line for line in (evidence / "arm.log").read_text(errors="replace").splitlines()
                if "warning:" in line]
    metrics.update(text=int(sizes[0]), data=int(sizes[1]), bss=int(sizes[2]),
                   bin_bytes=n, bin_sha256=hashlib.sha256(image.read_bytes()).hexdigest(),
                   flash_limit=flash_limit, flash_free=flash_limit - n,
                   ram_fixed=ram_fixed, ram_limit=ram_limit, ram_margin=ram_limit - ram_fixed,
                   warnings=warnings)
    if n > flash_limit or not 0 < ram_fixed < ram_limit:
        raise RuntimeError("application memory limits exceeded")
    if min_stack is not None and ram_limit - ram_fixed < min_stack:
        raise RuntimeError("static stack reservation below established minimum")
    if target != "h4" and warnings:
        raise RuntimeError("unexpected ARM build warnings")
    if target == "h4":
        # Known, not fixed by MP1: CMSIS clobber and legacy linker RWX warning.
        if any("listing the stack pointer register 'sp'" not in w and
               "LOAD segment with RWX permissions" not in w for w in warnings):
            raise RuntimeError("new H4 build warning")
        metrics["h4_installable"] = False
        metrics["h4_stock_cal_overlap_bytes"] = max(0, n - 0x23800)
        print("H4 REFERENCE ONLY: do not flash the inherited image")

    if target in ("f1", "rc4"):
        targets = (["test-battery"] if target == "f1" else []) + F1_TESTS
        if target == "f1" and (source / "tools/mp/test_capabilities.py").exists():
            targets.append("test-rf-contract")
        run(["make", "-C", directory, f"-j{jobs}", "-k", *targets],
            source, evidence / "f1-native.log")
    else:
        sim = source / "tools/sim"
        (sim / "out").mkdir(exist_ok=True)
        defs = [] if target == "h4" else ["-DDT_V2", "-DDT_FV2", "-DDT_SCALE2=3"]
        defs += {"fv2c": ["-DDT_FV2_REVC"], "fv3": ["-DDT_FV3"]}.get(target, [])
        font = "../../vna_modules/dt_fonts.c" if target == "h4" else "../../NANOVNA_F_V2/dt_fonts_x15.c"
        exe = sim / "out/mp-sim"
        run(["gcc", "-O1", "-g", "-w", "-fsanitize=address,undefined",
             "-fno-sanitize=object-size", "-fno-sanitize-recover=undefined", *defs,
             "-I../..", "-I../../vna_modules", "-I../../NANOVNA_F_V2",
             "-o", exe, "dt_sim.c", "../../vna_modules/dt_screens.c",
             "../../vna_modules/dt_gfx.c", font, "-lm"], sim, evidence / "sim-build.log")
        args = ["--update", evidence / "h4-observed.txt"] if target == "h4" else []
        run([exe, *args], sim, evidence / "sim.log", env)
        if b"ALL PASSED: 0 failure(s)" not in (evidence / "sim.log").read_bytes():
            raise RuntimeError("simulator did not report passing functional tests")
        if target == "fv3" and (source / "tools/mp/test_fv3_receiver.py").exists():
            ds = ["-DDT_V2","-DDT_FV2","-DDT_SCALE2=3","-DDT_FV3","-DDT_FV3_TOOLBOX"]
            gfx = ["../../vna_modules/dt_screens.c","../../vna_modules/dt_gfx.c",font,"-lm"]
            opts = ["gcc","-O1","-g","-w","-fno-strict-aliasing","-fsanitize=undefined",
                    "-fno-sanitize-recover=undefined",*ds,"-I../..","-I../../vna_modules","-I../../NANOVNA_F_V2"]
            for test, src in (("fv3-toolbox-ui","dt_sim.c"),("fv3-s21-storage-filter","s21_f1_test.c")):
                testexe = sim / "out" / test
                run([*opts,"-o",testexe,src,*gfx],sim,evidence/f"{test}-build.log")
                run([testexe],sim,evidence/f"{test}.log")
            run([sys.executable,source/"tools/mp/test_fv3_receiver.py"],source,evidence/"fv3-receiver.log")
        if target == "fv2d" and (source / "tools/sim/fv2_usb_test.c").exists():
            ds = ["-DDT_V2","-DDT_FV2","-DDT_SCALE2=3","-DDT_FV2D_TOOLBOX"]
            gfx = ["../../vna_modules/dt_screens.c","../../vna_modules/dt_gfx.c",font,"-lm"]
            opts = ["gcc","-O1","-g","-w","-fno-strict-aliasing","-fsanitize=undefined",
                    "-fno-sanitize-recover=undefined",*ds,"-I../..","-I../../vna_modules","-I../../NANOVNA_F_V2"]
            for test, src in (("fv2d-toolbox-ui","dt_sim.c"),("fv2d-s21-storage-filter","s21_f1_test.c"),
                              ("fv2d-usb","fv2_usb_test.c")):
                testexe = sim / "out" / test
                run([*opts,"-D_GNU_SOURCE","-o",testexe,src,*gfx],sim,evidence/f"{test}-build.log")
                run([testexe],sim,evidence/f"{test}.log")
            run([sys.executable,source/"tools/mp/test_fv3_s11.py"],source,evidence/"fv2d-s11-native.log")
            run([sys.executable,source/"tools/mp/test_fv2d_receiver.py"],source,evidence/"fv2d-receiver.log")
            run([sys.executable,source/"tools/pc/check_fv2d_toolbox_image.py",image],source,evidence/"fv2d-image-check.log")
            if metrics["ram_margin"] < 16384:
                raise RuntimeError("F2D candidate has less than 16 KiB free before stack")
        if target == "h4":
            compare_h4(source, evidence, metrics)
            storage = sim / "out/mp-storage"
            run(["gcc", "-O1", "-w", "-DNANOVNA_F303", "-Istub", "-I../..",
                 "-I../../vna_modules", "-o", storage, "storage_test.c", "-lm"],
                sim, evidence / "storage-build.log")
            run([storage], sim, evidence / "storage.log")
            if b"ALL PASSED: 0 failure(s)" not in (evidence / "storage.log").read_bytes():
                raise RuntimeError("storage simulator did not report PASS")
        elif target == "fv3":
            # MP2a checks execute the production sweep with synthetic RF and
            # verify candidate structure; older refs remain buildable.
            if (source / "tools/mp/test_fv3_s11.py").exists():
                run([sys.executable, source / "tools/mp/test_fv3_s11.py"], source,
                    evidence / "fv3-s11-native.log")
                run([sys.executable, source / "tools/mp/test_fv3_image.py"], source,
                    evidence / "fv3-image-tests.log")
                run([sys.executable, (source / "tools/pc/check_fv3_toolbox_image.py" if (source / "tools/pc/check_fv3_toolbox_image.py").exists() else source / "tools/pc/check_fv3_mp2a_image.py"), image], source,
                    evidence / "fv3-image-check.log")
            run(["make", "-C", directory, "v3check"], source, evidence / "v3check-build.log")
            for variant in (0, 1):
                for f in (50000, 23500000, 135000000, 3000000000):
                    run([build / "v3check", variant, f], source,
                        evidence / f"v3check-{variant}-{f}.log")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target", choices=TARGETS)
    parser.add_argument("--ref", help="committed Git ref (default: HEAD, RC4 fixed for rc4)")
    parser.add_argument("--out", required=True, type=Path, help="new/empty evidence directory")
    parser.add_argument("--jobs", default=2, type=int)
    parser.add_argument("--h4-version", help="fix only H4 version macro for controlled code comparison")
    parser.add_argument("--source-date-epoch", type=int, help="fix compiler build timestamp for cross-commit comparison (default: commit timestamp)")
    args = parser.parse_args()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    if args.target == "rc4" and args.ref and output("git", "rev-parse", args.ref) != RC4:
        parser.error("rc4 target is frozen to the RC4 commit")
    ref = RC4 if args.target == "rc4" else args.ref or "HEAD"
    commit = output("git", "rev-parse", f"{ref}^{{commit}}")
    epoch = args.source_date_epoch if args.source_date_epoch is not None else int(output("git", "show", "-s", "--format=%ct", commit))
    if epoch < 0:
        parser.error("--source-date-epoch must be nonnegative")
    # H4 main.c embeds __DATE__ and __TIME__. GCC honors SOURCE_DATE_EPOCH.
    os.environ["SOURCE_DATE_EPOCH"] = str(epoch)
    os.environ["TZ"] = "UTC"
    evidence = args.out.resolve()
    if evidence.exists() and any(evidence.iterdir()):
        parser.error("--out must be new or empty")
    # Never write generated files inside tracked source during a baseline run.
    evidence.mkdir(parents=True, exist_ok=True)
    metrics = {"target": args.target, "commit": commit, "baseline_bat4": BAT4,
               "arm_compiler": output("arm-none-eabi-gcc", "--version").splitlines()[0],
               "host_compiler": output("gcc", "--version").splitlines()[0],
               "h4_version_override": args.h4_version, "source_date_epoch": epoch, "status": "FAIL"}
    try:
        if "xPack GNU Arm Embedded GCC" not in metrics["arm_compiler"] or "14.2.1 20241119" not in metrics["arm_compiler"]:
            raise RuntimeError("use verified xPack 14.2.1-1.1 toolchain")
        with tempfile.TemporaryDirectory(prefix="dipstick-mp-") as tmp:
            source = Path(tmp) / "source"
            output("git", "worktree", "add", "--detach", str(source), commit)
            try:
                build_and_test(args.target, source, evidence, args.jobs, metrics, args.h4_version)
                if output("git", "status", "--porcelain", "--untracked-files=no", cwd=source):
                    raise RuntimeError("build modified tracked source")
            finally:
                output("git", "worktree", "remove", "--force", str(source))
        metrics["status"] = "PASS_WITH_KNOWN_H4_GOLDEN_FAIL" if metrics.get("h4_golden", {}).get("status") == "KNOWN_BASELINE_FAIL" else "PASS"
    except (OSError, ValueError, KeyError, RuntimeError, subprocess.CalledProcessError) as exc:
        metrics["error"] = str(exc)
        print(f"FAIL {args.target}: {exc}", file=sys.stderr)
    finally:
        (evidence / "metrics.json").write_text(json.dumps(metrics, indent=2) + "\n")
        print(json.dumps(metrics, indent=2))
    return 1 if metrics["status"] == "FAIL" else 0


if __name__ == "__main__":
    sys.exit(main())
