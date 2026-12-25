# Adversarial review — Erdős #864 witness

## Objections considered

1. **Witness validity.** Checked by direct brute force over all 351
   unordered pairs (a ≤ b): exactly one repeated sum, 316, with 13
   representations. verify864.py is stdlib-only and independent of the
   search code. Negative controls (perturbed, duplicated, out-of-range)
   are all rejected.
2. **Convention.** Representations counted with a ≤ b, doubles included,
   matching erdosproblems.com/864 and Formal Conjectures
   `HasAtMostOneRepeatedSum`. The repeated sum 316 = 2·158 has no double
   representation in A (158 ∉ A), so the count 13 is the symmetric pairs;
   all other sums are unique under either convention.
3. **Minimality.** Not claimed. Annealing attempts below 315 reached
   objective 4 at N = 310 and N = 305, objective 6 at N = 300 and
   N = 295 (90–120 s each, seeds 111/222/333/444), without a witness;
   that is not evidence of nonexistence. Least N for size 26 remains
   unknown to us. The N = 315 run (seed 555) found the witness in 23 s;
   an N = 320 witness (seed 777) was also found and reproduced exactly
   (same move count) on rerun. The search is timing-dependent, the
   witness verification is not.
4. **Priority.** A Zenodo archive by another group (mentioned in the
   2026-12-22 exposition follow-up, zenodo.25127673) was not inspected
   file-by-file; if it contains a 26-point witness at N ≤ 315, priority
   for the bound belongs there. Our searches of OEIS/Zenodo/DataCite
   abstracts and December 2026 submissions found none.
5. **Asymptotics.** One finite witness says nothing about the
   2/√3 constant. 26/√315 ≈ 1.465 > √2, consistent with small-N
   ratios exceeding the asymptotic upper bound; no contradiction.

## Verdict

Finite claim stands: F(315) ≥ 26 with the displayed witness.
Class: **partial (explicit witness / lower bound)**. Heuristic search,
exact verification; no solver-trusted component.
