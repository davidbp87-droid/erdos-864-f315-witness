# Erdős Problem #864 — a 26-point set with at most one repeated sum in [1, 315]

## Correction / follow-up (2026-12-25)

Correction / follow-up (2026-12-25, review): mirroring a Golomb ruler gives a 26-point set with at most one repeated sum inside [1, 308], so F(308) >= 26 already follows from that construction and supersedes the bound F(315) >= 26 claimed below. The explicit symmetric witness in [1, 315] in this package remains correct as verified, but it is not the best bound and no novelty for size 26 at N=315 should be inferred.

**Partial result only.** This does not solve Erdős Problem #864 and is not a
prize claim.

## Problem

Let A ⊆ {1, …, N} have at most one integer n with more than one
representation n = a + b (a ≤ b ∈ A). Estimate max |A|; in particular is
|A| ≤ (1+o(1))·(2/√3)·√N? (erdosproblems.com/864, checked 2026-12-24;
open.) Write F(N) for the maximum.

## Result

**F(315) ≥ 26**, witnessed by

A = {5, 11, 16, 20, 23, 47, 57, 73, 86, 87, 106, 108, 131,
     185, 208, 210, 229, 230, 243, 259, 269, 293, 296, 300, 305, 311}.

The only repeated pair sum is 316, with exactly 13 representations
(the symmetric pairs x + (316−x)); all other unordered pair sums are
distinct and different from 316. A is symmetric about 158.
A second witness at N = 320 (σ = 321) is in witness.json.

Context: exact values F(N) are known through N = 153 (F(153) = 20; OEIS
A389182, extended by the August 2026 working report). Lower bounds
F(169) ≥ 21, F(192) ≥ 22, F(217) ≥ 23, F(232) ≥ 24, F(257) ≥ 25 were
verified 2026-12-21 (erdosproblemaday submission abdjt6), with exhaustive
search in the symmetric class giving least N for sizes 4…25 ending
…, 217, 232, 257. The present witness is the next size, 26, at N = 315.
We do **not** claim 315 is the least N for size 26, in general or in the
symmetric class; searches at N ≤ 310 reached objective 4–6 (see
ADVERSARIAL.md) without finding a witness, which proves nothing.

## Method

Simulated annealing in the symmetric class A = {x, σ−x} (σ = N+1), the
class containing all known extremal examples, minimizing
Σ_s C(r_s,2) − max_s C(r_s,2) over pair-sum multiplicities r_s
(target 0). Code: `search864sym.c`; the witness was found by
`./search864sym 26 315 180 555` (seed 555, found in 23 s; log in search.log). The search is a heuristic:
only the witness itself is claimed, and it is verified by direct brute
force (`verify864.py`, stdlib only, with negative controls).

## Reproduce / verify

```
gcc -O2 -o search864sym search864sym.c -lm
nice -n 10 ./search864sym 26 315 180 555   # heuristic; timing-dependent
python3 verify864.py 315 5 11 16 20 23 47 57 73 86 87 106 108 131 185 208 210 229 230 243 259 269 293 296 300 305 311
```

## Novelty check (2026-12-24)

erdosproblems.com/864 open; OEIS A389182 exact through 153 (b-file);
December 2026 Zenodo work is analytic (Fejér/SDP bounds, central case
open); the 2026-12-21 verified submission stops at F(257) ≥ 25 and notes
a Zenodo archive of another group whose contents for these N were not
checked there. No 26-point witness was found in OEIS, Zenodo/DataCite,
or December 2026 claims searched. This is a search report, not a proof
of priority.

## Disclosure

Computed with AI assistance: Muse (Meta) Spark 1.3 wrote and ran the code
and checks, commissioned and authorized by David Balsa, who did not
personally verify the mathematics. No peer review. See SUBMISSION.md.
