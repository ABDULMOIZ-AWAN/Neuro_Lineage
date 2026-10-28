#!/usr/bin/env python3
# Component owner: unconfirmed (proposed data preparation script).
"""Data preparation script (NOT graded code; declared in the report).

STATUS: not written yet. Wait for the instructor's reply before depending on it.
The fallback is to write edges.csv by hand from the reference lists.

Plan:
  1. Read the paper list (one paper per line, with layer).
  2. Look up each title, record the source paperId and year, confirm by eye.
  3. For each paper fetch its references; keep only references whose paperId is in the set.
  4. Write records.csv (id,title,year,layer) and edges.csv (citing_id,cited_id) in a stable order.
  5. Apply the year rule, self-loop rule and duplicate rule in ONE place and log every rejection.
  6. Run tools/check_dataset.py for the density report.
  7. Spot-check 10-15 edges against the PDFs and log them in data/SOURCES.md.
Never fill edges from memory or from an AI model.
"""
raise SystemExit("build_dataset.py is not written yet")
