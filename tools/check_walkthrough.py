# Component owner: Owais bin Fahim (independent verification).
"""Drive the normal CLI with the walkthrough inputs. Run from the project root."""
from pathlib import Path
from tempfile import TemporaryDirectory
import re
import shutil
import subprocess
import sys

exe = str(Path(sys.argv[1]).resolve())
fixture = Path("data/fixtures/console8")


def drive(directory, keys, code=0):
    args = [exe] if directory is None else [exe, str(directory)]
    proc = subprocess.run(args, input="".join(f"{key}\n" for key in keys),
                          capture_output=True, text=True, encoding="utf-8", timeout=30)
    assert proc.returncode == code, (args, proc.returncode, proc.stderr)
    return proc.stdout, proc.stderr


def ordered(screen, *parts):
    pos = 0
    for part in parts:
        at = screen.find(part, pos)
        assert at >= 0, (part, screen[pos:])
        pos = at + len(part)


def run(directory, keys, *parts):
    screen, err = drive(directory, keys)
    assert not err, err
    ordered(screen, *parts)
    return screen


def restored(screen, heading, prompt="> "):
    views = [p.partition(prompt)[0] for p in screen.split("\n" + heading + "\n")[1:]]
    assert len(views) >= 2 and views[0] == views[1], (heading, views)


for folder, n, edges, term, title, paper in [
    (None, 38, 82, "Random Forests", "Random Forests", 107),
    (fixture, 8, 8, "  OBJECT DETECTION  ", "Road Scene Analysis", 41),
]:
    row = 1 if n == 38 else 2
    screen = run(folder, ["abc", 99, 1, " ", term, n+1, row, 0, 0, 0,
                          2, 4, 1, 0, 0, 0, 3, -1, n+1, 3, 1, 0, 0,
                          4, n+1, n, 0, 0, 5, "xyz", 999, paper, 0, 0,
                          6, 1, 0, 2, 0, 3, 0, 0, 0],
                 f"{n} papers loaded | {edges} citations", "from 0 to 6", "Enter a search term.",
                 f"Paper ID {paper}", "Browse by category", "Autonomous Driving",
                 "Top 3 |", "Paper catalogue", "ID 999 missing", f"ID {paper} found",
                 " | agree | Hash:", "ID 14 found | Bucket 2 | chain length 3 | nodes examined 2",
                 "ID 20 missing | Bucket 2 | chain length 3 | nodes examined 3",
                 "Mean ns/lookup", "Exiting NeuroLineage.")
    restored(screen, f'Search results for "{term.strip()}"')
    restored(screen, "AI Applications")
    restored(screen, "Top 3 | Direct citations received in this dataset", "Select rank: ")
    restored(screen, "Paper catalogue")
    assert "DISAGREE" not in screen
    for doc in ["README.md", "docs/report.md", "docs/timing_results.md"]:
        after = Path(doc).read_text(encoding="utf-8").split("| Papers | Buckets |")[1]
        table = "| Papers | Buckets |" + after.split("\n\n", 1)[0].rstrip()
        assert table in screen and table.count("\n|") == 5, doc

# Exact title, substring, all-words and exact tag ordering.
for term, ids in [("object detection", [31,41]), ("scene ana", [41]),
                  ("analysis road", [41]), ("medical imaging", [32,43])]:
    screen = run(fixture, [1,term,0,0,0], "Search results")
    assert [int(i) for i in re.findall(r"\| ID (\d+) \|", screen)] == ids

for layer, names in enumerate([
    ["Probability (1)", "ID 12 |", "Statistical Learning (1)", "ID 11 |"],
    ["Neural Networks (1)", "ID 21 |"],
    ["Detection (1)", "ID 31 |", "Segmentation (1)", "ID 32 |"],
    ["Autonomous Driving (2)", "ID 41 |", "ID 42 |", "Medical Imaging (1)", "ID 43 |"],
], 1):
    run(fixture, [2,layer,0,0,0], *names)
run(None, [2,4,0,0,0], "Autonomous Driving (4)", "Energy (2)", "Medical Imaging (1)", "Robotics (3)")

# Search and category rows offer the same actions before choosing a paper.
screen = run(fixture, [1,"object detection","r",9,2,0,"M",2,2,4,3,0,0,0,0],
             "ID 31 |", "ID 41 |", "R. View references", "C. View citing papers", "M. Compare",
             "Which paper?", "from 0 to 2", "References of Road Scene Analysis",
             "41 -> 21", 'Back to Search results for "object detection"',
             "First paper: Road Scene Analysis", "Select the second paper by row number",
             "Shared ID 21", "43 -> 32 -> 21", "2 shared reachable references", "Exiting NeuroLineage.")
restored(screen, 'Search results for "object detection"')
screen = run(None, [2,2,"R",0,"C",2,0,0,0,0], "Normalization (1)", "ID 208 |",
             "R. View references", "Which paper?", "Normalization (1)", "Which paper?",
             "Citing papers for Batch Normalization", "Hop 1 (direct)", "208 <- 307",
             "Hop 2 (indirect)", "0. Back to Deep Learning:", "Normalization (1)", "Exiting NeuroLineage.")
restored(screen, "Deep Learning")
screen = run(None, [1,"vision","C"], "ID 309 |", "Which paper?")
assert screen.count("Choice [0-6]") == 1

# Miss, suggested topic, references, comparison by browse, Back through the original list.
screen = run(fixture, [1,"automatic vehicle cleaner","bad",1,1,1,0,3,2,4,3,0,0,2,0,0,
                       "k",2,1,0,0,0,"c",0,"r","zzzquux","0",0],
             "Recognized tag: vehicle", "Choose a listed option", "View Autonomous Driving papers (2)",
             "Paper ID 41", "3 distinct papers | farthest hop 2", "Paper ID 41",
             "First paper: Road Scene Analysis", "Clinical Scan Analysis | Each arrow means cites.",
             "43 -> 32 -> 21", "2 shared reachable references", "Paper ID 41",
             "Paper ID 42", "Available keywords", "2. medical imaging", "Keyword: medical imaging",
             "ID 32 |", "ID 43 |", "Paper ID 32", "Browse by category", 'No matches for "zzzquux"',
             "Try:", "Exiting NeuroLineage.")
restored(screen, "Autonomous Driving")
assert "View " not in screen.split('No matches for "zzzquux".')[1].split("0. Back")[0]
screen = run(fixture, [3,8,2,2,0,0,0,0], "Paper ID 31", "ID 41 |", "ID 42 |")
assert re.findall(r"\| ID (\d+) \|", screen)[:8] == ["21","31","11","12","32","41","42","43"]
run(fixture, [5,12,1,0,0,41,2,0,0,0,0], "No references from this paper",
    "No papers in this collection cite Road Scene Analysis.")
run(fixture, [5,43,1,0,0,0,0], "4 distinct papers | farthest hop 3")

run(None, [2,3,0,0,0], "Medical Imaging (1)", "ID 308 |")
# The actual production demo, including comparison and the diagram's exact path.
run(None, [1,"SegMarsViT",1,0,0,0,2,4,0,0,
           5,410,1,0,3,1,"Multi-Task Visual Perception",1,0,0,307,2,0,0,0,3,5,0,6,2,0,0,0],
    'Search results for "SegMarsViT"', "Paper ID 410", "Browse by category",
    "Autonomous Driving (4)", "Energy (2)", "Medical Imaging (1)", "Robotics (3)",
    "410 -> 307 -> 208 -> 102", "7 distinct papers", "Shared ID 307",
    "7 shared reachable references", "Citing papers for Pyramid Scene Parsing Network",
    "307 <- 410", "Top 5 |", "ID 103 |", "ID 102 |", "ID 208 |", "ID 206 |", "ID 305 |",
    "ID 14 found | Bucket 2")
# EOF at a nested Compare search row must unwind all screens without another Home.
screen = run(fixture, [4,6,3,1,"medical imaging"], "First paper: Road Scene Analysis", "ID 43 |")
assert screen.count("Choice [0-6]") == 1 and screen.rstrip().endswith(">")

with TemporaryDirectory() as tmp:
    folder = Path(tmp) / "custom data"
    folder.mkdir()
    _, err = drive(folder, [], code=1)
    assert "records.csv" in err and "cannot open file" in err
    records, citations = folder / "records.csv", folder / "edges.csv"
    records.write_text("id,title,year,layer\n", encoding="utf-8")
    citations.write_text("citing_id,cited_id\n", encoding="utf-8")
    run(folder, [1,0,3,0,4,0,2,4,0,0,0], "0 papers loaded", "No papers to search",
        "No papers available", "No papers to display", "AI Applications (0)", "No papers to display")
    with records.open("a", encoding="utf-8") as f:
        f.write("88,One paper,2001,4\n")
    run(folder, [3,1,1,1,0,0,0,0], "1 paper loaded", "Top 1 |", "Paper ID 88",
        "Topic unavailable", "0 distinct papers | farthest hop 0")
    records.write_text("id,title,year,layer\n1,A,2000,1\n2,B,2000,1\n", encoding="utf-8")
    citations.write_text("citing_id,cited_id\n1,2\n2,1\n", encoding="utf-8")
    ring = run(folder, [5,1,1,0,0,0,0], "ID 2 |", "1 distinct paper | farthest hop 1")
    assert "ID 1 |" not in ring
    shutil.copyfile(fixture / "records.csv", records)
    shutil.copyfile(fixture / "edges.csv", citations)
    with records.open("a", encoding="utf-8") as f:
        f.write("\n41,Duplicate,2020,4,vehicle\n")
    with citations.open("a", encoding="utf-8") as f:
        f.write("\n41,31\n41,999\n41,41\n11,43\n")
    screen, err = drive(folder, [0])
    ordered(screen, "8 papers loaded | 8 citations", "Exiting NeuroLineage.")
    for reason in ["duplicate paper ID", "duplicate citation", "unknown cited ID", "self-loop",
                   "cited year is later than citing year"]:
        assert reason in err, err
print("Walkthrough passed: six options on both datasets, recovery K/C/R/0, grouped rows and Back,")
print("both comparison pickers, 410 demo, measured timings, custom path, nested EOF and loader cases.")
