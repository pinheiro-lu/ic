# v0.4.0 — simplified global variable-factor DP

Source commit: 6a8bdf32cbb3a6fd2e7cd75b5298abc277544eca.
Date: 2026-12-07.
Originally registered as v0.3.0-alpha.1; subsequently recorded as v0.4.1, and finally renumbered to v0.4.0 without source changes.

The active development solver uses multipliers 2–46, one descending pass, global lazy memoization, a fixed-base-46 initial upper bound, and pruning by remaining instruction budget. There is no dense precomputation and no logarithmic lower bound. Exact costs and failed-budget lower bounds are cached separately. Define TWO_PASS only to reproduce the comparative experiment.

## Partial benchmarks

- Single global cache, puzzles sorted by maximum target, ascending: 340/1200 completed in 18.029 seconds before timeout. 12,004,914 cached states, 601,168,643 recursive calls, last sampled RSS 475,084 KiB. 48,248 instructions, equal to the optimized exact DP on these puzzles.
- One-pass vs two-pass comparison (10 common completed puzzles): 2,230 instructions each; 10,659,924 vs 10,455,954 states; 442.0M vs 405.9M calls; 12.91 vs 14.21 seconds. Concurrent execution and timeouts limit conclusions.
- Magnitude-stratified samples: see corrected_full_summary.csv. Reported extrapolation of about 107 minutes serial is provisional, based on completed cases only; large cases were censored, and cache reuse across strata was not measured. Four-thread extrapolation is hypothetical; this implementation is single-threaded.
- 358 distinct puzzles validated in the extended benchmark. Full dataset execution and score are not established for this revision; no Kaggle submission was made.

## Run

Compile using `g++ -std=c++17 -O3 src/santa2026_corrected_dp.cpp -o corrected_dp`.

Input is whitespace-separated: number of puzzles; for each puzzle, id, number of starting values, number of targets, value limit, starting values, then targets. Output is one JSON record per completed puzzle, including the program and statistics. All puzzles in one invocation share the cache. To reproduce ascending magnitude order, sort the input puzzles by maximum target first.

This is the current development version, not a frozen validated release. Historical releases remain in Git.
