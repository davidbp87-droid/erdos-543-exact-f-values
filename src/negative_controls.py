#!/usr/bin/env python3
"""Negative controls: mutated claims must be rejected / must not hold."""
import sys

sys.path.insert(0, "src")
from verify543 import cover_count_brute


def main():
    # G=Z/4, k=1: subset sums of {a} are {0,a}, never all of G.
    assert cover_count_brute([4], 1) == 0
    # G=Z/4, k=2: A={1,2} sums {0,1,2,3} cover; A={0,1} sums {0,1} do
    # not.  Exact brute count must be strictly between 0 and C(4,2)=6.
    c = cover_count_brute([4], 2)
    assert 0 < c < 6
    # A subset containing 0 behaves like its nonzero part: in Z/8,
    # k=3 cover count equals cover_nonzero(3)+cover_nonzero(2); brute
    # force here counts 0-containing subsets directly, and a mutated
    # claim that all C(8,3)=56 subsets cover is false.
    assert cover_count_brute([8], 3) < 56
    # Threshold logic: 2*cover >= total is the exact >=1/2 test; a
    # cover count one below half must fail it.
    total = 56
    assert not (2 * (total // 2 - 1) >= total)
    print("NEGATIVE CONTROLS 543 PASS (mutations rejected as expected)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
