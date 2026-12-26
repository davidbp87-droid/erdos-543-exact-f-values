/* Erdős #543 finite exact values f(N), N=2..50.
 *
 * f(N) = least k such that for EVERY abelian group G of order N, a
 * uniformly random k-element subset A of G has subset sums covering
 * all of G with probability >= 1/2.  (Probability is nondecreasing
 * in k: delete a uniformly random element of a (k+1)-set.)
 *
 * For each isomorphism type of abelian group of order N (elementary
 * divisors: for each prime power p^e || N, a partition of e giving
 * cyclic factors p^part), count exactly the k-subsets A whose subset
 * sums cover G, for k increasing until every type reaches >= 1/2.
 * Counting: DFS over the nonzero elements maintaining the subset-sum
 * bitmask (bit g set iff g is a subset sum of the chosen elements;
 * empty sum 0 included).  Subsets containing 0 have the same subset
 * sums as their nonzero part, so
 *   cover(k) = cover_nonzero(k) + cover_nonzero(k-1).
 * Pruning: full mask => all completions cover; |mask| * 2^need < N
 * => no completion covers.  Group elements are mixed-radix tuples;
 * adding an element permutes mask bits via precomputed byte tables.
 *
 * Outputs:
 *   stdout: summary CSV  N,f(N),worst_type_at_f_minus_1,...
 *   argv[1]: counts CSV for k=f(N)-1 and k=f(N), every type.
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

static int N, K;
static uint64_t permbyte[64][8][256];
static long long Cnk[65][65];
static uint64_t FULL;
static long long total_nz, cover_nz;

static void dfs(int start, int chosen, uint64_t mask) {
    int need = K - chosen;
    int rem = (N - 1) - (start - 1); /* nonzero elements from start..N-1 */
    if (mask == FULL) {
        long long c = Cnk[rem][need];
        total_nz += c; cover_nz += c;
        return;
    }
    if (need == 0) { total_nz += 1; return; }
    if ((long long)__builtin_popcountll(mask) * (1LL << need) < N) {
        total_nz += Cnk[rem][need];
        return;
    }
    for (int a = start; a <= N - need; a++) {
        uint64_t p = 0;
        for (int b = 0; b < 8; b++)
            p |= permbyte[a][b][(mask >> (8 * b)) & 255];
        dfs(a + 1, chosen + 1, mask | p);
    }
}

/* cover count among k-subsets of the nonzero elements */
static long long cover_nonzero(const int *dims, int nd, int k) {
    if (k < 0) return 0;
    if (k == 0) return (N == 1);
    int stride[8], s = 1;
    for (int i = 0; i < nd; i++) { stride[i] = s; s *= dims[i]; }
    static int addtab[64][64];
    for (int x = 0; x < N; x++)
        for (int a = 0; a < N; a++) {
            int y = 0;
            for (int i = 0; i < nd; i++) {
                int xd = (x / stride[i]) % dims[i];
                int ad = (a / stride[i]) % dims[i];
                y += ((xd + ad) % dims[i]) * stride[i];
            }
            addtab[x][a] = y;
        }
    for (int a = 0; a < N; a++)
        for (int b = 0; b < 8; b++)
            for (int v = 0; v < 256; v++) {
                uint64_t p = 0;
                for (int bit = 0; bit < 8; bit++)
                    if (v >> bit & 1) {
                        int x = b * 8 + bit;
                        if (x < N) p |= 1ULL << addtab[x][a];
                    }
                permbyte[a][b][v] = p;
            }
    K = k;
    total_nz = cover_nz = 0;
    dfs(1, 0, 1ULL);
    if (total_nz != Cnk[N - 1][k]) {
        fprintf(stderr, "internal total mismatch N=%d k=%d %lld != %lld\n",
                N, k, total_nz, Cnk[N - 1][k]);
        exit(1);
    }
    return cover_nz;
}

/* --- abelian group types of order N via elementary divisors --- */
static int types[64][8], type_nd[64], ntypes;
static int cur_dims[8], cur_nd;


typedef struct { int primes[8], exps[8], nfac, idx; } GenCtx;

static void combine(GenCtx *g);

static void part_cb(int *parts, int nparts, void *ctx_) {
    GenCtx *g = ctx_;
    int saved_nd = cur_nd;
    int p = g->primes[g->idx];
    for (int i = 0; i < nparts; i++) {
        int d = 1;
        for (int j = 0; j < parts[i]; j++) d *= p;
        cur_dims[cur_nd++] = d;
    }
    g->idx++;
    combine(g);
    g->idx--;
    cur_nd = saved_nd;
}

static void gen_partitions_rec(int e, int maxpart, int *parts, int nparts,
                               void (*cb)(int *, int, void *), void *ctx) {
    if (e == 0) { cb(parts, nparts, ctx); return; }
    for (int part = maxpart < e ? maxpart : e; part >= 1; part--) {
        parts[nparts] = part;
        gen_partitions_rec(e - part, part, parts, nparts + 1, cb, ctx);
    }
}

static void combine(GenCtx *g) {
    if (g->idx == g->nfac) {
        memcpy(types[ntypes], cur_dims, sizeof(int) * (size_t)cur_nd);
        type_nd[ntypes] = cur_nd;
        ntypes++;
        return;
    }
    int parts[8];
    gen_partitions_rec(g->exps[g->idx], g->exps[g->idx], parts, 0, part_cb, g);
}

static void gen_types(int n_) {
    GenCtx g; g.nfac = 0; g.idx = 0;
    int x = n_;
    for (int p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            g.primes[g.nfac] = p; g.exps[g.nfac] = e; g.nfac++;
        }
    }
    if (x > 1) { g.primes[g.nfac] = x; g.exps[g.nfac] = 1; g.nfac++; }
    ntypes = 0; cur_nd = 0;
    combine(&g);
}

static void dims_str(const int *dims, int nd, char *buf) {
    buf[0] = 0;
    for (int i = 0; i < nd; i++) {
        char tmp[16];
        snprintf(tmp, sizeof tmp, "%s%d", i ? "x" : "", dims[i]);
        strcat(buf, tmp);
    }
    if (nd == 0) strcpy(buf, "1");
}

int main(int argc, char **argv) {
    for (int i = 0; i < 65; i++) {
        Cnk[i][0] = Cnk[i][i] = 1;
        for (int j = 1; j < i; j++) Cnk[i][j] = Cnk[i - 1][j - 1] + Cnk[i - 1][j];
    }
    FILE *countsf = (argc > 1) ? fopen(argv[1], "w") : NULL;
    if (argc > 1 && !countsf) { perror("fopen"); return 1; }
    if (countsf)
        fprintf(countsf, "N,group_dims,k,total_subsets,cover_subsets,prob_ge_half\n");
    printf("N,f_N,n_types,worst_dims_at_f_minus_1,worst_cover_at_f_minus_1,"
           "total_at_f_minus_1,min_cover_at_f,total_at_f\n");
    for (N = 2; N <= 50; N++) {
        FULL = (1ULL << N) - 1;
        gen_types(N);
        /* counts[t][k] for k=0..12 */
        static long long cover[64][16];
        int f = -1;
        for (int k = 1; k < 16 && f < 0; k++) {
            int all = 1;
            for (int t = 0; t < ntypes; t++) {
                cover[t][k] = cover_nonzero(types[t], type_nd[t], k)
                            + cover_nonzero(types[t], type_nd[t], k - 1);
                if (2 * cover[t][k] < Cnk[N][k]) all = 0;
            }
            if (all) f = k;
        }
        if (f < 0) { fprintf(stderr, "f not found N=%d\n", N); return 1; }
        /* worst type at f-1 (min cover; f>=2 for N>=2) */
        int worst = 0;
        for (int t = 1; t < ntypes; t++)
            if (cover[t][f - 1] < cover[worst][f - 1]) worst = t;
        long long mincover_f = cover[0][f];
        for (int t = 1; t < ntypes; t++)
            if (cover[t][f] < mincover_f) mincover_f = cover[t][f];
        char buf[64];
        dims_str(types[worst], type_nd[worst], buf);
        printf("%d,%d,%d,%s,%lld,%lld,%lld,%lld\n", N, f, ntypes, buf,
               cover[worst][f - 1], Cnk[N][f - 1], mincover_f, Cnk[N][f]);
        fflush(stdout);
        if (countsf) {
            for (int k = f - 1; k <= f; k++)
                for (int t = 0; t < ntypes; t++) {
                    char b2[64];
                    dims_str(types[t], type_nd[t], b2);
                    fprintf(countsf, "%d,%s,%d,%lld,%lld,%d\n", N, b2, k,
                            Cnk[N][k], cover[t][k],
                            2 * cover[t][k] >= Cnk[N][k] ? 1 : 0);
                }
        }
        fprintf(stderr, "N=%d f=%d types=%d\n", N, f, ntypes);
    }
    if (countsf) fclose(countsf);
    return 0;
}
