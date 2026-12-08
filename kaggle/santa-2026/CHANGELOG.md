# Changelog — Santa 2026

## v0.4.1 — 2026-12-07

Version number corrected from v0.3.0-alpha.1; solver source unchanged.

- Active solver: variable-factor DP (2–46), a single descending multiplier pass, global lazy memoization, and best-cost pruning only.
- Removed dense precomputation and magnitude lower bounds.
- 340/1,200 puzzles completed in 18.029 s before timeout, with 48,248 instructions, matching the optimized exact DP on the same subset.
- Extended benchmarks validated 358 distinct puzzles. Full score and runtime remain unknown. See `results/corrected_dp.md`.
- Historical releases remain available; no stable release or Kaggle submission is claimed for this version.

## v0.4.0 — historical benchmark (registered 2026-12-07)

- Optimized exact variable-factor Horner DP, multipliers 2–46.
- 278,106 scored and 55,997 practice instructions; hybrid portfolio 277,617 and 55,935.
- Historical source restored at 69246d3f6c29; snapshot: `release/santa-2026-v0.4.0`.

## v0.3.0 — benchmark 2026-12-03 (registered retroactively)

- Fixed-base Horner, bases 2–74.
- 366,512 scored and 74,280 practice instructions; hybrid portfolio 366,487 and 74,274.
- Original source commit d095117af03e; snapshot: `release/santa-2026-v0.3.0`.

## v0.2.0 — 2026-11-27

- Added validated positional-base solvers for bases 2–74.
- Selects the shortest generated program independently for every puzzle.
- Scored dataset: **397,208** instructions across 1,000 puzzles (max 745 per puzzle).
- Practice dataset: **80,511** instructions across 200 puzzles (max 742 per puzzle).
- Best fixed base was 36 (406,983 scored instructions).
- Retained the original v0.1.0 baseline, all experiment branches, and recorded hashes.
- This release records only locally validated results; no official Kaggle score is claimed.

## v0.1.0 — 2026-11-27

- Initial binary powers with register recycling.
- Scored dataset: 902,521 instructions.
- Practice dataset: 197,840 instructions.
- Independent interpreter and unit tests.
