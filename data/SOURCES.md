# Data sources and spot-check log

## Production import, 5 December 2026

- Source: `D:\Downloads\NeuroLineage_Final_Replaced_Papers.xlsx`.
- Workbook SHA-256: `278b9f44aab9579a6b53faa8174b409ab42bb0eb17f4b7b8752e872ce42702b9`.
- `Papers` was exported in workbook row order to `records.csv`, including keywords. `Verified edges` was exported in workbook row order to `edges.csv`, with citing-to-cited direction preserved.
- The workbook's `Verification log` contains 82 rows labeled `VERIFIED`; its edge pairs match the 82 exported edges. It records citing PDF URLs, reference locators, bibliography entries and notes. The workbook also contains `Edges for review` and `Audit report` sheets with additional provenance and review notes.
- These verification statuses are the workbook's claims. This import checked the log against the edge list but did not independently inspect the cited PDFs or establish independent human verification for every edge. Preserve the workbook as the evidence source and have the team review its logs and cited references against course requirements.
- Import checks: 38 unique paper IDs; layer counts 8, 10, 10, 10; 82 unique edges; no unknown endpoints or self-loops. These structural checks do not verify citation authenticity.
- On 5 December 2026 the live CSV rows and order were compared again with the workbook sheets and matched exactly; all active edge pairs matched `VERIFIED` rows in the log.
- The workbook's `Audit report` describes several application papers as benchmark evaluations rather than evidence of deployed systems, including IDs 406, 408, 409 and 410. Do not claim real-world deployment from those benchmarks alone; consult the workbook for the individual qualifications.

## Layer 4 sectors in the frozen export

The first tag gives self-driving (404, 405, 406, 410), robotics (401, 402, 403), energy (407, 408) and medical imaging (409). The console calls the self-driving group Autonomous Driving. The actual split is 4/3/2/1. The planning target was 2–3 per sector.

## How edges were built

The runtime pairs come from the workbook's Verified edges sheet described above. The process used to establish each bibliography match and any human spot-checks must be supported by the workbook evidence and team records. The separate Python checker validates the exported structure and counts.

## Spot-check log (10-15 edges checked against the PDF reference lists)
| Edge (citing -> cited) | Checked by | PDF reference list confirms? |
|---|---|---|

## Edges added by hand (only after checking the PDF)
| Edge | Added by | Reason |
|---|---|---|
