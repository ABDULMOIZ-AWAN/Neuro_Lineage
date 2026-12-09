# Component owner: Owais bin Fahim (independent verification).
"""Capture actual process results for the six independent C++ smoke assertions."""
from pathlib import Path
import subprocess


def capture_smoke(cli, scratch):
    fixture = Path("data/fixtures/console8").resolve()
    missing_records = scratch / "only edges"
    missing_edges = scratch / "only records"
    missing_records.mkdir()
    missing_edges.mkdir()
    (missing_records / "edges.csv").write_text("citing_id,cited_id\n", encoding="utf-8")
    # Exercise fatal cleanup after the loader has populated both list and hash.
    (missing_edges / "records.csv").write_bytes((fixture / "records.csv").read_bytes())
    for name, args, keys in [
        ("default", [], ""), ("fixture", [fixture], ""), ("exit", [], "0\n"),
        ("missing_records", [missing_records], ""), ("missing_edges", [missing_edges], ""),
        ("usage", [fixture, fixture], ""),
    ]:
        try:
            result = subprocess.run([cli, *args], input=keys, text=True, encoding="utf-8",
                                    capture_output=True, timeout=15)
            stdout, stderr, code = result.stdout, result.stderr, str(result.returncode)
        except subprocess.TimeoutExpired:
            stdout, stderr, code = "", "CLI did not terminate within 15 seconds", "timeout"
        for ext, value in [("out", stdout), ("err", stderr), ("code", code)]:
            (scratch / f"{name}.{ext}").write_text(value, encoding="utf-8")
