# v0.4.0 — optimized variable-factor Horner DP

Registered retroactively on 2026-12-07. Source commit: 69246d3f6c29f7cf621e7a07453c91d79e3bbbc0.
The restored C++ source is byte-for-byte identical to the historical benchmark source (Git blob e4fda13e4a7d185c118254ec2eea67e44e457f1c).

- Multipliers 2–46; exact quotient/remainder recurrence.
- Dense DP through 5,000,000; magnitude lower bound; iterative deepening; two passes over factors; puzzle-local memoization.
- Four worker threads in the historical full benchmark (reported wall time 67.8 seconds).

| Dataset | Puzzles | Pure variable DP | Historical hybrid portfolio | Max pure program |
|---|---:|---:|---:|---:|
| Scored | 1000 | 278,106 | 277,617 | 504 |
| Practice | 200 | 55,997 | 55,935 | 503 |

Counts and instruction totals were rechecked against the retained historical output CSVs at registration; independent program validation was reported in the original benchmark. No new full run or Kaggle submission is claimed. Hybrid totals are historical comparisons, not the score of this C++ solver alone.

## Reproduce

```sh
g++ -std=c++17 -O3 -pthread src/santa2026_variable_dp.cpp -o variable_dp
./variable_dp 4 < puzzles.txt > results.jsonl
```

Whitespace-separated input: number of puzzles; for each puzzle, id, number of starting values, number of targets, value limit, starting values, then targets. JSONL output includes programs and search statistics. Output order may differ under multithreading.

This historical milestone is superseded by v0.4.1 for active development.
