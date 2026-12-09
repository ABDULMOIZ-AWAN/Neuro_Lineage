# Faeza Aamir — Merge sort and Top K

*Draft for member review, based on the agreed role.*

I’m responsible for the Track B ranking. In `src/ranking.cpp`, `buildRanking` collects pointers to the stored papers and merge-sorts them by citation count, then by earlier year and smaller ID. `topK` takes the requested prefix for the console. The fifth place illustrates why both tie-breaks matter: papers 305 and 307 each have six citations and the same publication year, so 305 comes first. My role includes the ranking unit cases and providing Owais with a member-checked Top 5 tally for the integration comparison.

[ranking.cpp](../../src/ranking.cpp) · [test_ranking.cpp](../../tests/test_ranking.cpp) · [hand_answers.md](../../data/expected/hand_answers.md)

Personal work, lab provenance and commit or PR references await member confirmation.

CMS ID: 541330
