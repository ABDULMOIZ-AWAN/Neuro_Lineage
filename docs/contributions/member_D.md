# Faeza Aamir — Merge sort and Top K

My component is the Track B ranking and Top K query. Merge sort orders pointers to papers by citation count, then by earlier publication year and smaller ID. Papers 305 and 307 tie on count and year, so 305 takes fifth place in the production ranking. The ranking tests cover both tie-breaks and the limits on K. I collected and manually verified the papers in Layer 2 and Layer 4 energy and medical imaging.

[ranking.cpp](../../src/ranking.cpp) · [test_ranking.cpp](../../tests/test_ranking.cpp) · [hand_answers.md](../../data/expected/hand_answers.md)

CMS ID: 541330
