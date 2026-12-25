#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #864 witness.
Checks |A|, range, and that at most one sum has >1 representation a+b (a<=b).
Negative controls: perturbed / duplicated / out-of-range sets must fail.
Usage: verify864.py N a1 a2 ... as
"""
import sys
from collections import Counter

def check(N, A):
    if len(set(A)) != len(A): return False, "duplicate elements"
    if any(a < 1 or a > N for a in A): return False, "out of range"
    c = Counter(a + b for i, a in enumerate(A) for b in A[i:])
    bad = {s: r for s, r in c.items() if r > 1}
    if len(bad) > 1: return False, f"repeated sums {bad}"
    return True, f"repeated sums {bad}"

def main():
    N = int(sys.argv[1]); A = [int(x) for x in sys.argv[2:]]
    ok, msg = check(N, A)
    print(f"|A|={len(A)} N={N} valid={ok} {msg}")
    # negative controls
    pert = list(A)
    for i in range(len(A)):
        if A[i] + 1 not in A and A[i] + 1 <= N:
            pert[i] = A[i] + 1; break
    print("negative control perturbed:", check(N, pert))
    print("negative control duplicate:", check(N, A[:-1] + [A[0]]))
    print("negative control out-of-range:", check(N, A[:-1] + [N + 1]))
    allok = ok and not check(N, pert)[0] and not check(N, A[:-1] + [A[0]])[0] \
        and not check(N, A[:-1] + [N + 1])[0]
    print("OVERALL", "PASS" if allok else "FAIL")
    sys.exit(0 if allok else 1)

if __name__ == "__main__":
    main()
