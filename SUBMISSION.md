# Submission — Erdős Problem #864 (partial, explicit witness)

Repository: https://github.com/davidbp87-droid/erdos-864-f315-witness

**Author:** David Balsa <davidbp87@gmail.com>
**Consent to publish:** yes.
**AI disclosure:** Muse (Meta) Spark 1.3 wrote and ran the code and the
checks, commissioned and authorized by David Balsa. David Balsa authorized
this work and did not personally verify the mathematics. No peer review;
no professional mathematician has checked this.

## Claim (partial result; does not solve #864)

F(315) ≥ 26, where F(N) is the largest |A|, A ⊆ {1,…,N}, with at most one
integer having more than one representation a+b (a ≤ b ∈ A). Witness:

A = {5, 11, 16, 20, 23, 47, 57, 73, 86, 87, 106, 108, 131,
     185, 208, 210, 229, 230, 243, 259, 269, 293, 296, 300, 305, 311},

whose only repeated pair sum is 316 (13 representations, the symmetric
pairs). A second witness at N = 320 is included in witness.json. This extends the verified lower-bound sequence
F(169) ≥ 21, F(192) ≥ 22, F(217) ≥ 23, F(232) ≥ 24, F(257) ≥ 25
(2026-12-21) to size 26. Minimality of N = 315 is not claimed.

Found by simulated annealing in the symmetric class (search864sym.c,
seed 555); verified by independent brute force (verify864.py, stdlib,
with negative controls). Details in README.md and ADVERSARIAL.md.

— David Balsa <davidbp87@gmail.com>
