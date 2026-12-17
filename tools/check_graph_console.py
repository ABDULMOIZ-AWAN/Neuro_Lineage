# Component owner: Owais bin Fahim (independent verification).
"""Independent traversal and compare checks against the normal executable."""
from pathlib import Path
import re
import sys
import subprocess
from tempfile import TemporaryDirectory
from shutil import copyfile

exe = str(Path(sys.argv[1]).resolve())


def run(directory, keys):
    p = subprocess.run([exe, str(directory)], input="\n".join(map(str, keys))+"\n",
                       text=True, encoding="utf-8", capture_output=True, timeout=15, check=True)
    assert not p.stderr, p.stderr
    return p.stdout


def ids(screen):
    return [int(v) for v in re.findall(r"^ID (\d+) \|", screen, re.M)]


prod = run("data", [5,410,1,0,0,0,0])
assert ids(prod) == [307,309,310,207,208,102,103]
groups = re.split(r"^Hop \d+ \((?:in)?direct\)\s*$", prod, flags=re.M)
assert [ids(group) for group in groups[1:]] == [[307,309,310],[207,208],[102,103]]
assert "7 distinct papers | farthest hop 3" in prod and "L1 2 L2 2 L3 3 L4 0" in prod

fixture = "data/fixtures/console8"
reverse = run(fixture, [5,21,2,0,0,0,0])
assert ids(reverse) == [31,32,41,42,43] and "5 distinct papers | farthest hop 2" in reverse
compare = run(fixture, [5,41,3,1,"medical imaging",2,0,0,0,0])
for text in ["Shared ID 21", "Shared ID 11", "41 -> 21", "43 -> 32 -> 21",
             "41 -> 21 -> 11", "43 -> 32 -> 21 -> 11", "2 shared reachable references"]:
    assert text in compare, text
other = run(fixture, [5,41,3,2,4,1,2,1,1,0,3,0,0,0,0])
assert "Choose a different paper." in other and "0 shared reachable references" in other
assert other.count("Paper ID 41") == 3

with TemporaryDirectory() as temp:
    for name in ["records", "edges"]:
        copyfile(f"data/fixtures/cycle_{name}.csv", Path(temp)/f"{name}.csv")
    cycle = run(temp, [5,1,1,0,0,0,0])
    assert ids(cycle) == [2,3] and "2 distinct papers | farthest hop 2" in cycle
print("Graph console passed: production 410 hops/layers, citing papers, shared paths, same paper, empty overlap, cancel, cycle")
