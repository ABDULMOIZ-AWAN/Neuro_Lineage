# Component owner: Owais bin Fahim (independent verification).
"""Drive the built executable on the production CSVs from the project directory."""
from pathlib import Path
import subprocess
import sys

commands = [5, 999, 102, 0, 0, 6, 1, 0, 2, 0, 3, 0, 0, 5, 102, 0, 0, 3, 2, 2, 0, 0, 0]
result = subprocess.run([str(Path(sys.argv[1]).resolve()), "data"],
                        input="".join(f"{n}\n" for n in commands), text=True,
                        encoding="utf-8", capture_output=True, timeout=15, check=True)
screen = result.stdout
assert not result.stderr, result.stderr
assert "DISAGREE" not in screen and " | agree | Hash: ID " in screen
pos = 0
for marker in [
    "Accepted papers: 38 | Accepted citations: 82", "Rejected record rows: 0 | Rejected edge rows: 0",
    "Advanced ID lookup", "ID 999 missing", "Advanced ID lookup",
    "ID 102 found | Bucket 1", "Paper ID 102", "0. Back to ID lookup", "Advanced ID lookup",
    "Diagnostics", "List: found", "List: missing",
    "ID 14 found | Bucket 2 | chain length 3 | nodes examined 2",
    "ID 20 missing | Bucket 2 | chain length 3 | nodes examined 3", "Mean ns/lookup | 5 trials x 1000 present IDs",
    "Advanced ID lookup", "ID 102 found | Bucket 1", "Paper ID 102",
    "Top 2 | Direct citations received in this dataset", "Select rank: ", "Paper ID 102",
    "0. Back to Top 2", "Top 2 | Direct citations received in this dataset", "Select rank: ",
]:
    hit = screen.find(marker, pos)
    assert hit >= 0, (marker, screen[pos:])
    pos = hit + len(marker)
heading = "Top 2 | Direct citations received in this dataset"
rows = [part.partition("Select rank: ")[0] for part in screen.split(heading)[1:]]
assert len(rows) == 2 and rows[0] == rows[1]
print("Production console passed: hashed load, ID hit/miss/back, diagnostics, collision, Top K/back")
