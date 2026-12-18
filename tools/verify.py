# Component owner: Owais bin Fahim (independent verification).
"""Fresh GCC build and regressions. Run in the live project root. Outputs go to a temp dir."""
import argparse
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

from cases.launch_smoke import capture_smoke

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("--sanitize", action="store_true")
parser.add_argument("--suite", choices=["cases", "verification", "assessed", "all"], default="all")
args = parser.parse_args()
flags = ["g++", "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-Werror", "-Iinclude"]
if args.sanitize:
    flags += ["-O1", "-g", "-fno-omit-frame-pointer", "-fsanitize=address,undefined"]
    os.environ["ASAN_OPTIONS"] = "detect_leaks=1:halt_on_error=1"
    os.environ["UBSAN_OPTIONS"] = "halt_on_error=1:print_stacktrace=1"
else:
    flags += ["-O2"]

failures = []
named_groups = ("list", "loader", "hash", "ranking", "graph", "edge_cases", "integration", "console_ui", "smoke")
named_totals = [0, 0, 0, 0]  # passing/failing cases, then passing/failing assertions


def check(name, cmd, *, named=False):
    try:
        result = subprocess.run(cmd, capture_output=True, encoding="utf-8", errors="replace", timeout=90)
    except subprocess.TimeoutExpired as exc:
        failures.append(name)
        print(f"FAIL {name}: expected completion within 90 seconds, timed out. Last output: {exc.stdout!r}", flush=True)
        return
    if named:
        totals = re.search(r"^Cases (\d+) passed, (\d+) failed \| Assertions (\d+) passed, (\d+) failed$",
                           result.stdout, re.M)
        if totals:
            for i, count in enumerate(totals.groups()):
                named_totals[i] += int(count)
        elif not result.returncode:
            failures.append(name + " (missing case counts)")
    if named and not result.returncode:
        print("\n".join(line for line in result.stdout.splitlines() if line.startswith("PASS CASE ")))
    if result.returncode:
        failures.append(name)
        print(f"FAIL {name} (exit {result.returncode})\n{result.stdout}{result.stderr}", flush=True)
    else:
        print(f"PASS {name}  {(result.stdout + result.stderr).strip().splitlines()[-1]}", flush=True)


with tempfile.TemporaryDirectory(prefix="neurolineage-") as tmp:
    build = Path(tmp)
    suffix = ".exe" if os.name == "nt" else ""
    objects = []
    for src in sorted(Path("src").glob("*.cpp")):
        if src.stem == "main":
            continue
        obj = build / (src.stem + ".o")
        subprocess.run([*flags, "-c", src, "-o", obj], check=True)
        objects.append(obj)

    def executable(src):
        binary = build / (src.stem + suffix)
        subprocess.run([*flags, src, *objects, "-o", binary], check=True)
        return binary

    print("Build flags:", " ".join(flags), flush=True)
    if args.suite != "assessed":
        cli = executable(Path("src/main.cpp"))
        for group in named_groups:
            src = Path("tools/cases") / f"test_{group}.cpp"
            scratch = build / (src.stem + "-scratch")
            scratch.mkdir()
            if src.stem == "test_smoke":
                capture_smoke(cli, scratch)
            check("independent/" + src.stem, [executable(src), scratch], named=True)
    if args.suite in {"all", "verification"}:
        for src in sorted(Path("tools").glob("check_*.cpp")) + [Path("tools/cases/check_lifetime.cpp")]:
            extra = [build / "storage-scratch"] if src.stem == "check_storage" else []
            check(src.stem, [executable(src), *extra])
        for src in [Path("tests/test_smoke.cpp"), Path("tests/test_console_ui.cpp"), Path("tests/test_list.cpp")]:
            check(src.stem, [executable(src)])
        for name in ["hash_console", "graph_console", "walkthrough"]:
            check(name, [sys.executable, "-B", f"tools/check_{name}.py", cli])
        check("dataset", [sys.executable, "-B", "tools/check_dataset.py", "data/records.csv", "data/edges.csv"])
        check("dataset checker", [sys.executable, "-B", "-m", "unittest", "discover", "-s", "tests",
                                  "-p", "test_dataset_checker.py", "-v"])
        banned = re.search(r"^BANNED = (.+)$", Path("Makefile").read_text(), re.M).group(1)
        matches = [str(p) for d in ["src", "include"] for p in Path(d).glob("*")
                   if p.is_file() and re.search(banned, p.read_text(encoding="utf-8"))]
        if matches:
            failures.append(f"banned containers: {matches}")
        else:
            print("PASS no banned containers in src/ or include/")
    if args.suite in {"all", "assessed"}:
        for src in sorted(Path("tests").glob("test_*.cpp")):
            if args.suite == "all" and src.stem in {"test_smoke", "test_console_ui", "test_list"}:
                continue
            check(src.stem, [executable(src)])
if args.suite != "assessed":
    cp, cf, ap, af = named_totals
    print(f"Independent suite: {cp} cases passed, {cf} failed; {ap} assertions passed, {af} failed")
    if cp + cf != 6 * len(named_groups):
        failures.append("incomplete independent case count")
print("Failed checks:", ", ".join(failures) or "none")
sys.exit(bool(failures))
