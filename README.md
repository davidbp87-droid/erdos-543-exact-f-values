# Erdős Problem #543 — exact f(N) for N = 2..50 (random subset sums)

Author/submitter: David Balsa <davidbp87@gmail.com>.
Produced with AI assistance (Muse Spark 1.3). David Balsa authorised
the work and did **not** personally check the mathematics. No peer
review. This is a **finite partial result only**: it is not a complete
solution of Erdős Problem #543 and is not prize-eligible.

## Problem

Define $f(N)$ as the least $k$ such that, for **every** abelian group
$G$ of order $N$, a uniformly random $k$-element subset $A\subseteq G$
has, with probability at least $1/2$, subset sums
$\{\sum_{x\in S}x : S\subseteq A\}$ covering all of $G$. Erdős asked
whether $f(N)\le\log_2 N+o(\log\log N)$. The quantifier is worst-case
over abelian groups of order $N$; this package does not replace it by
the cyclic group alone (for prime $N$ the group is necessarily
cyclic).

## Prior work (declared)

- Erdős–Rényi (1965): $f(N)\le\log_2 N+O(\log\log N)$.
- Erdős–Hall: an $o(\log\log\log N)$ improvement is impossible in
  general.
- Ma–Tang, arXiv:2602.05768 (submitted 2026-02-05, revised
  2026-03-19; human–AI collaboration involving ChatGPT-5.2 Pro
  declared by the authors), claim to confirm Erdős's belief that the
  $O(\log\log N)$ term cannot be improved to $o(\log\log N)$, via
  $f(p)\ge\log_2 p+(\frac1{2\log2}+o(1))\log\log p$ for primes $p$.
  This package does not reprove or rely on that asymptotic claim.

Novelty check dated **2026-12-26**: web searches for the statement
and recent claims; Erdős Problem a Day submissions; Zenodo and
DataCite (no December 2026 Zenodo claim and no Erdős Problem a Day
submission for #543 located); OEIS by description ("subset sums
random abelian group covering") — no matching OEIS sequence located,
so there was no b-file/Links section to inspect. Absence of a located
source is not a priority claim.

## Finite claim

Exact values $f(N)$ for $2\le N\le50$, over **all** abelian group
isomorphism types of order $N$ (`data/f_values.csv`, with exact
threshold counts for every type at $k=f(N)-1$ and $k=f(N)$ in
`data/counts_threshold.csv`):

| f(N) | N |
|---:|---|
| 1 | 2 |
| 3 | 3–4 |
| 4 | 5–8 |
| 5 | 9–14 |
| 6 | 15–26 |
| 7 | 27–44 |
| 8 | 45–50 |

($f(N)=2$ never occurs in range.) The worst group type at $k=f(N)-1$
is usually, but not always, cyclic: e.g. at $N=25$ the worst type is
$(\mathbb Z/5)^2$, where **no** 5-subset has covering subset sums
(cover count $0$ of $\binom{25}{5}=53130$), while at $k=6$ the count
is $90960$ of $\binom{25}{6}=177100$. At $N=36$ the worst type at
$k=6$ is $\mathbb Z/4\times\mathbb Z/3\times\mathbb Z/3$; at $N=50$
it is $\mathbb Z/2\times\mathbb Z/5\times\mathbb Z/5$. Nothing is
claimed for $N>50$.

## Method

For each $N$ and each elementary-divisor type, exact counting of
$k$-subsets whose subset sums cover $G$, for $k$ increasing until
every type reaches probability $\ge1/2$ (exact integer test
$2\cdot\text{cover}\ge\binom Nk$; monotonicity in $k$ by deleting a
random element of a $(k+1)$-set). DFS over nonzero elements
maintaining the subset-sum bitmask, with full-mask and
$|\text{mask}|\cdot2^{\text{need}}<N$ pruning; subsets containing $0$
are accounted by $\text{cover}(k)=\text{cover}_{\ne0}(k)+
\text{cover}_{\ne0}(k-1)$ since adjoining $0$ does not change subset
sums.

## Reproduction

```sh
./run.sh
```

compiles `src/census543.c`, reruns the census, diffs regenerated
data against `data/`, then runs independent Python verification
(`src/verify543.py`: brute force over all types, subsets $A$
including $0$-containing ones, and subsets of $A$ for $N\le16$;
exact-integer threshold logic for $N\le50$; adversarial spot check of
the $N=25$, $(\mathbb Z/5)^2$ counts) and negative controls
(`src/negative_controls.py`). Logs are in `logs/`.
