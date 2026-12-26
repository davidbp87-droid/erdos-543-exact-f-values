# Erdős #543 — finite partial advance (exact f(N), N = 2..50)

Submitter: David Balsa <davidbp87@gmail.com>
Publication consent: yes.
Disclosure: this work was produced with AI assistance, Muse Spark 1.3.
David Balsa authorised the work and did not personally check the
mathematics. There has been no peer review.
Scope: finite partial result only — not a complete solution of
Erdős Problem #543 and not prize-eligible.

## Claim

With $f(N)$ the least $k$ such that for every abelian group $G$ of
order $N$ a uniformly random $k$-subset of $G$ has covering subset
sums with probability at least $1/2$, exact computation over all
abelian group types gives: $f(2)=1$; $f(N)=3$ for $N=3$–$4$; $4$ for
$N=5$–$8$; $5$ for $N=9$–$14$; $6$ for $N=15$–$26$; $7$ for
$N=27$–$44$; $8$ for $N=45$–$50$. Exact threshold counts for every
group type at $k=f(N)-1$ and $k=f(N)$ are in
`data/counts_threshold.csv`; summary in `data/f_values.csv`. No claim
for $N>50$.

## Prior work declared

Erdős–Rényi 1965 ($f(N)\le\log_2N+O(\log\log N)$); Erdős–Hall
($o(\log\log\log N)$ improvement impossible in general); Ma–Tang,
arXiv:2602.05768 (Feb/Mar 2026, human–AI collaboration declared),
claiming the asymptotic question is settled negatively for primes —
not reproved or relied on here. Novelty check 2026-12-26 (Erdős
Problem a Day, Zenodo, DataCite, OEIS by description incl.
b-files/Links where a matching sequence is returned — none was
located): no Erdős Problem a Day submission and no December 2026
Zenodo claim for #543 was located. That is not a priority claim.

## Verification

`./run.sh` recompiles and reruns the census (exact DFS counting over
all abelian group types), diffs regenerated data against `data/`,
and runs an independent Python brute-force verification ($N\le16$,
plus spot checks) and negative controls. See `README.md`.

Signed: David Balsa <davidbp87@gmail.com>
