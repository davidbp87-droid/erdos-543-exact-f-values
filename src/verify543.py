#!/usr/bin/env python3
"""Independent verification for Erdős #543 exact f(N), N=2..50.

Different code paths from src/census543.c:
  * N<=16: brute force in Python over every abelian group type
    (elementary divisors generated independently), every k-subset A
    (including subsets containing 0, unlike the C nonzero reduction),
    and every subset of A, directly from the definition.  f(N) and
    the threshold counts are compared with the CSVs.
  * All N<=50: CSV logic checked with exact integer arithmetic
    (2*cover >= total), totals = C(N,k), at k=f(N) every type reaches
    >=1/2, at k=f(N)-1 the worst type is <1/2, type count matches an
    independent partition-based count, and f(N) >= ceil(log2 N)
    (necessary since |subset sums| <= 2^k).
"""
import csv
import itertools
import math
import sys
from collections import defaultdict


def partitions(e, maxpart=None):
    if e == 0:
        yield []
        return
    for part in range(min(maxpart or e, e), 0, -1):
        for rest in partitions(e - part, part):
            yield [part] + rest


def group_types(N):
    fac = []
    x = N
    p = 2
    while p * p <= x:
        if x % p == 0:
            e = 0
            while x % p == 0:
                x //= p
                e += 1
            fac.append((p, e))
        p += 1
    if x > 1:
        fac.append((x, 1))
    types = [[]]
    for p, e in fac:
        types = [t + [p ** part for part in parts]
                 for t in types for parts in partitions(e)]
    return types


def elements(dims):
    return list(itertools.product(*[range(d) for d in dims]))


def add(a, b, dims):
    return tuple((x + y) % d for x, y, d in zip(a, b, dims))


def cover_count_brute(dims, k):
    G = elements(dims)
    N = len(G)
    cover = 0
    for A in itertools.combinations(G, k):
        sums = {tuple(0 for _ in dims)}
        for a in A:
            sums |= {add(s, a, dims) for s in list(sums)}
        if len(sums) == N:
            cover += 1
    return cover


def dims_str(dims):
    return "x".join(str(d) for d in dims)


def main():
    summary = {int(r["N"]): r for r in csv.DictReader(open("data/f_values.csv"))}
    assert sorted(summary) == list(range(2, 51))
    counts = defaultdict(dict)  # (N,k) -> dims_str -> (total, cover)
    for row in csv.DictReader(open("data/counts_threshold.csv")):
        N, k = int(row["N"]), int(row["k"])
        total, cover = int(row["total_subsets"]), int(row["cover_subsets"])
        assert total == math.comb(N, k)
        assert 0 <= cover <= total
        assert int(row["prob_ge_half"]) == (1 if 2 * cover >= total else 0)
        counts[(N, k)][row["group_dims"]] = (total, cover)

    for N in range(2, 51):
        f = int(summary[N]["f_N"])
        types = group_types(N)
        assert int(summary[N]["n_types"]) == len(types), N
        assert f >= math.ceil(math.log2(N)), N
        for k in (f - 1, f):
            assert set(counts[(N, k)]) == {dims_str(t) for t in types}, (N, k)
        assert all(2 * c >= t for t, c in counts[(N, f)].values()), N
        assert any(2 * c < t for t, c in counts[(N, f - 1)].values()), N
        worst = min(counts[(N, f - 1)].items(), key=lambda kv: kv[1][1])
        assert summary[N]["worst_dims_at_f_minus_1"] == worst[0], N
        assert int(summary[N]["worst_cover_at_f_minus_1"]) == worst[1][1]
        assert int(summary[N]["min_cover_at_f"]) == min(
            c for _, c in counts[(N, f)].values())

    for N in range(2, 17):
        f = int(summary[N]["f_N"])
        for dims in group_types(N):
            for k in (f - 1, f):
                brute = cover_count_brute(dims, k)
                assert counts[(N, k)][dims_str(dims)][1] == brute, (N, dims, k)
        print(f"N={N} brute-force Python f={f} threshold counts OK")
    # Adversarial spot check beyond brute range: the striking
    # cover=0 entry at N=25, G=(Z/5)^2, k=5, and its k=6 count.
    assert cover_count_brute([5, 5], 5) == 0
    assert cover_count_brute([5, 5], 6) == counts[(25, 6)]["5x5"][1] == 90960
    print("spot check N=25 (Z/5)^2 k=5 cover=0, k=6 cover=90960 OK")
    print("CSV threshold logic OK for N=2..50 (exact integer comparisons)")
    print("VERIFY543 PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())
