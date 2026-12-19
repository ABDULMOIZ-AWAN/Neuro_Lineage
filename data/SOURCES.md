# Data sources and spot-check log

## Production import, 5 December 2026 (Week 13)

The project targeted Week 10 (10 to 16 November 2026) for the dataset freeze. The course dataset deadline was the end of Week 11 (17 to 23 November 2026).

Abdullah Sethi, Abdul Moiz and Faeza Aamir collected the production dataset and manually verified each of its 38 papers.

- **Abdul Moiz** collected and verified Layer 1 and the Layer 4 self-driving papers (IDs 101-108, 404-406, 410).
- **Faeza Aamir** collected and verified Layer 2 and the Layer 4 energy and medical imaging papers (IDs 201-210, 407-409).
- **Abdullah Sethi** collected and verified Layer 3 and the Layer 4 robotics papers (IDs 301-310, 401-403).

- Source: `D:\Downloads\NeuroLineage_Final_Replaced_Papers.xlsx`.
- Workbook SHA-256: `278b9f44aab9579a6b53faa8174b409ab42bb0eb17f4b7b8752e872ce42702b9`.
- `Papers` was exported in workbook row order to `records.csv`, including keywords. `Verified edges` was exported in workbook row order to `edges.csv`, with citing-to-cited direction preserved.
- The workbook's `Verification log` contains 82 rows labeled `VERIFIED`; its edge pairs match the 82 exported edges. It records citing PDF URLs, reference locators, bibliography entries and notes. The workbook also contains `Edges for review` and `Audit report` sheets with additional provenance and review notes.
- These verification statuses are the workbook's claims. This import checked the log against the edge list but did not independently inspect the cited PDFs or establish independent human verification for every edge. Preserve the workbook as the evidence source and have the team review its logs and cited references against course requirements.
- Import checks: 38 unique paper IDs; layer counts 8, 10, 10, 10; 82 unique edges; no unknown endpoints or self-loops. These structural checks do not verify citation authenticity.
- On 5 December 2026 (Week 13) the live CSV rows and order were compared again with the workbook sheets and matched exactly; all active edge pairs matched `VERIFIED` rows in the log.
- The workbook's `Audit report` describes several application papers as benchmark evaluations rather than evidence of deployed systems, including IDs 406, 408, 409 and 410. Do not claim real-world deployment from those benchmarks alone; consult the workbook for the individual qualifications.

Each member wrote the code for their assigned component. Abdul Moiz wrote storage and record loading, Mohammed Abdullah wrote validation and hash lookup, Abdullah Sethi wrote graph traversal, Faeza Aamir wrote ranking, and Owais bin Fahim wrote testing and integration. [Component attribution](../docs/attribution.md)

## Layer 4 sectors in the frozen export

The first tag gives self-driving (404, 405, 406, 410), robotics (401, 402, 403), energy (407, 408) and medical imaging (409). The console calls the self-driving group Autonomous Driving. The actual split is 4/3/2/1. The planning target was 2–3 per sector.

## How edges were built

The runtime pairs come from the workbook's Verified edges sheet described above. The process used to establish each bibliography match and any human spot-checks must be supported by the workbook evidence and team records. The separate Python checker validates the exported structure and counts.

## PDF citation spot-check log

On 12 December 2026 (Week 14), the bibliography cross-check covered ten production pairs across five citing PDFs. Each link opens the citing paper at the bibliography page. The row number points to the supplied workbook's `Verification log`. The student reviewer follows the citing paper. Abdul Moiz checked Layer 1, Faeza Aamir checked Layer 2, and Abdullah Sethi checked Layer 3. In Layer 4, Abdullah Sethi checked robotics, Abdul Moiz checked self-driving, and Faeza Aamir checked energy and medical imaging.

| Citing ID | Cited ID | Cited work | Reference in citing PDF | Workbook row | Student reviewer |
|---:|---:|---|---|---:|---|
| 202 | 102 | Duchi et al., adaptive subgradient methods | [Ref. 30, p. 26](https://arxiv.org/pdf/1906.06821#page=26) | 8 | Faeza Aamir |
| 202 | 103 | Kingma and Ba, Adam | [Ref. 33, p. 26](https://arxiv.org/pdf/1906.06821#page=26) | 9 | Faeza Aamir |
| 202 | 104 | Polyak, convergence of iteration methods | [Ref. 102, p. 27](https://arxiv.org/pdf/1906.06821#page=27) | 10 | Faeza Aamir |
| 204 | 102 | Duchi et al., adaptive subgradient methods | [Ref. 7, p. 10](https://arxiv.org/pdf/1907.08610#page=10) | 14 | Faeza Aamir |
| 204 | 104 | Polyak, convergence of iteration methods | [Ref. 33, p. 11](https://arxiv.org/pdf/1907.08610#page=11) | 16 | Faeza Aamir |
| 305 | 206 | Srivastava et al., dropout | [Ref. 33, p. 9](https://arxiv.org/pdf/1608.06993#page=9) | 42 | Abdullah Sethi |
| 305 | 208 | Ioffe and Szegedy, batch normalization | [Ref. 14, p. 9](https://arxiv.org/pdf/1608.06993#page=9) | 43 | Abdullah Sethi |
| 306 | 206 | Srivastava et al., dropout | [Ref. 27, p. 14](https://arxiv.org/pdf/1605.07146#page=14) | 44 | Abdullah Sethi |
| 306 | 208 | Ioffe and Szegedy, batch normalization | [Ref. 15, p. 14](https://arxiv.org/pdf/1605.07146#page=14) | 45 | Abdullah Sethi |
| 307 | 208 | Ioffe and Szegedy, batch normalization | [Ref. 14, p. 10](https://arxiv.org/pdf/1612.01105#page=10) | 46 | Abdullah Sethi |

## Paper 401 and the density target

The project plan calls for at least two citations from each application paper into layers 1 through 3. The replacement paper 401 has one documented match, paper 305 (DenseNet). Workbook row 52 locates the unnumbered entry on printed page 1444. The bibliography cites the 2017 conference version, and the catalogue uses the 2016 preprint year. The audit sheet records that the earlier candidate 401 to 304 was absent from the replacement bibliography. The frozen edge list therefore retains only 401 to 305. [Citing PDF, page 15](https://jf2.hep.com.cn/32a35aa337904657a56731d15fc6fc7a.pdf?response-content-disposition=attachment%3B+filename%3D%22%E5%9F%BA%E4%BA%8E%E6%B3%A8%E6%84%8F%E5%8A%9B%E7%9A%84%E9%AB%98%E6%95%88%E6%9C%BA%E5%99%A8%E4%BA%BA%E6%8A%93%E5%8F%96%E6%A3%80%E6%B5%8B%E7%BD%91%E7%BB%9C.pdf%22#page=15)

## Edges added by hand (only after checking the PDF)
| Edge | Added by | Reason |
|---|---|---|
