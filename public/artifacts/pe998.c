/* PE998 — T(n) by structural enumeration.
 *
 * Every triangle whose minimal bounding square has integer side s has an
 * integer-coordinate optimal placement inside [0,s]^2, of one of two shapes:
 *
 *  FLUSH  F(s,t1,t2): (0,0),(0,d),(s,t1)  d=t1+t2, t1,t2>0, d<=s
 *         sides d, u1=sqrt(s^2+t1^2), u2=sqrt(s^2+t2^2)
 *         optimal  <=>  (s+t1)(s+t2) >= 2 s^2
 *
 *  BALANCED A(s,x,y): (0,0),(s,y),(x,s)  0<x,y<s, s^2+x^2, s^2+y^2,
 *         (s-x)^2+(s-y)^2 all perfect squares.
 *         optimal <=> (s+x)(s+y) >= 2s^2   OR  both
 *            (s-y)(s^2-y^2) + 2s(s-x)y >= s(s^2+y^2)
 *            2sx(s-y)     + (s-x)(s^2-x^2) >= s(s^2+x^2)
 *
 * t1,t2,x,y range over the "Pythagorean partners" of s: t in (0,s) with
 * s^2+t^2 a perfect square, obtained from the divisors m of s^2 with
 * s(sqrt2-1) <= m < s  via  t=(s^2/m-m)/2,  u=(s^2/m+m)/2.
 *
 * Usage: pe998 n [dumpfile]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

typedef long long ll;
typedef unsigned long long ull;
typedef __int128 lll;

static int *spf;

static ll isqrtll(ll x) {
    if (x < 0) return -1;
    ll r = (ll) sqrtl((long double) x);
    while (r > 0 && r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

#define MAXD 20000
static ll divbuf[MAXD];

/* partners */
#define MAXP 4096
static ll pt[MAXP], pu[MAXP];

/* collected balanced triangles: sides sorted + s */
typedef struct { ll s, p1, p2, p3; } Tri;
static Tri *btri; static long bcnt = 0, bcap = 0;

static void push_btri(ll s, ll a, ll b, ll c) {
    ll t;
    if (a > b) { t = a; a = b; b = t; }
    if (b > c) { t = b; b = c; c = t; }
    if (a > b) { t = a; a = b; b = t; }
    if (bcnt == bcap) { bcap = bcap ? bcap * 2 : 1024; btri = realloc(btri, bcap * sizeof(Tri)); }
    btri[bcnt].s = s; btri[bcnt].p1 = a; btri[bcnt].p2 = b; btri[bcnt].p3 = c; bcnt++;
}

static int cmpSides(const void *A, const void *B) {
    const Tri *x = A, *y = B;
    if (x->p1 != y->p1) return x->p1 < y->p1 ? -1 : 1;
    if (x->p2 != y->p2) return x->p2 < y->p2 ? -1 : 1;
    if (x->p3 != y->p3) return x->p3 < y->p3 ? -1 : 1;
    return 0;
}

static int cmpTri(const void *A, const void *B) {
    const Tri *x = A, *y = B;
    if (x->s != y->s) return x->s < y->s ? -1 : 1;
    if (x->p1 != y->p1) return x->p1 < y->p1 ? -1 : 1;
    if (x->p2 != y->p2) return x->p2 < y->p2 ? -1 : 1;
    if (x->p3 != y->p3) return x->p3 < y->p3 ? -1 : 1;
    return 0;
}

/* optional global duplicate check over every emitted triangle */
static Tri *alltri; static long acnt = 0, acap = 0; static int docheck = 0;
static void push_all(ll s, ll a, ll b, ll c) {
    if (!docheck) return;
    if (acnt == acap) { acap = acap ? acap * 2 : 1024; alltri = realloc(alltri, acap * sizeof(Tri)); }
    alltri[acnt].s = s; alltri[acnt].p1 = a; alltri[acnt].p2 = b; alltri[acnt].p3 = c; acnt++;
}

int main(int argc, char **argv) {
    ll n = (argc > 1) ? atoll(argv[1]) : 400;
    const char *dump = (argc > 2) ? argv[2] : NULL;
    if (argc > 3 && strcmp(argv[3], "check") == 0) docheck = 1;
    FILE *out = dump ? fopen(dump, "w") : NULL;

    spf = malloc((size_t)(n + 1) * sizeof(int));
    for (ll i = 0; i <= n; i++) spf[i] = 0;
    for (ll i = 2; i <= n; i++) {
        if (!spf[i]) for (ll j = i; j <= n; j += i) if (!spf[j]) spf[j] = (int) i;
    }

    ll total = 0, fcount = 0, bconfigs = 0;
    ll maxpartners = 0;
    double pairwork = 0;

    for (ll s = 1; s <= n; s++) {
        /* factor s, build all divisors of s^2 */
        ll m = s; int nd = 1; divbuf[0] = 1;
        while (m > 1) {
            int p = spf[m]; int e = 0;
            while (m % p == 0) { m /= p; e++; }
            int cur = nd; ll pk = 1;
            for (int k = 1; k <= 2 * e; k++) {
                pk *= p;
                for (int i = 0; i < cur; i++) {
                    if (nd >= MAXD) { fprintf(stderr, "MAXD overflow s=%lld\n", s); return 1; }
                    divbuf[nd++] = divbuf[i] * pk;
                }
            }
        }
        ll s2 = s * s;
        int np = 0;
        for (int i = 0; i < nd; i++) {
            ll d = divbuf[i];
            if (d >= s) continue;                       /* need t>0 */
            if ((d + s) * (d + s) < 2 * s2) continue;   /* need t<=s  (m >= s(sqrt2-1)) */
            ll nn = s2 / d;
            if (((nn - d) & 1LL)) continue;             /* parity: t integral */
            if (np >= MAXP) { fprintf(stderr, "MAXP overflow s=%lld\n", s); return 1; }
            pt[np] = (nn - d) / 2; pu[np] = (nn + d) / 2; np++;
        }
        if (np > maxpartners) maxpartners = np;
        /* sort partners ascending by t (insertion sort; np is small) */
        for (int i = 1; i < np; i++) {
            ll a = pt[i], b = pu[i]; int j = i - 1;
            while (j >= 0 && pt[j] > a) { pt[j+1] = pt[j]; pu[j+1] = pu[j]; j--; }
            pt[j+1] = a; pu[j+1] = b;
        }
        pairwork += (double) np * (np + 1) / 2;

        for (int i = 0; i < np; i++) {
            for (int j = i; j < np; j++) {
                ll t1 = pt[i], t2 = pt[j];
                /* ---- flush family ---- */
                if (t1 + t2 <= s && (s + t1) * (s + t2) >= 2 * s2) {
                    ll d = t1 + t2, u1 = pu[i], u2 = pu[j];
                    total += d + u1 + u2; fcount++;
                    push_all(s, d, u1, u2);
                    if (out) fprintf(out, "%lld %lld %lld %lld F\n", s, d, u1, u2);
                }
                /* ---- balanced family ---- */
                {
                    ll x = t1, y = t2;              /* both < s already */
                    ll A2 = (s - x) * (s - x) + (s - y) * (s - y);
                    ll A = isqrtll(A2);
                    if (A * A == A2) {
                        int ok = 0;
                        if ((s + x) * (s + y) >= 2 * s2) ok = 1;
                        else {
                            lll p = s - y, q = s - x;
                            lll i1 = p * (lll)(s2 - y * y) + (lll)2 * s * q * y;
                            lll r1 = (lll) s * (s2 + y * y);
                            lll i2 = (lll)2 * s * x * p + q * (lll)(s2 - x * x);
                            lll r2 = (lll) s * (s2 + x * x);
                            ok = (i1 >= r1 && i2 >= r2);
                        }
                        if (ok) { bconfigs++; push_btri(s, A, pu[i], pu[j]); }
                    }
                }
            }
        }
    }

    /* dedupe balanced triangles and drop those that are also flush triangles */
    qsort(btri, bcnt, sizeof(Tri), cmpTri);
    long bkept = 0, bdupF = 0, bdupB = 0;
    for (long i = 0; i < bcnt; i++) {
        if (i && cmpTri(&btri[i], &btri[i-1]) == 0) { bdupB++; continue; }
        ll s = btri[i].s, d = btri[i].p1, e1 = btri[i].p2, e2 = btri[i].p3;
        /* flush duplicate?  smallest side d with altitude s, feet inside */
        int isF = 0;
        if (d <= s) {
            ll t1 = isqrtll(e1 * e1 - s * s), t2 = isqrtll(e2 * e2 - s * s);
            if (t1 > 0 && t2 > 0 && t1 * t1 == e1 * e1 - s * s && t2 * t2 == e2 * e2 - s * s
                && t1 + t2 == d) isF = 1;
        }
        if (isF) { bdupF++; continue; }
        bkept++;
        total += d + e1 + e2;
        push_all(s, d, e1, e2);
        if (out) fprintf(out, "%lld %lld %lld %lld B\n", s, d, e1, e2);
    }
    if (out) fclose(out);
    printf("T(%lld) = %lld\n", n, total);
    printf("  flush triangles      : %lld\n", fcount);
    printf("  balanced configs     : %lld  (kept %ld, dup-of-flush %ld, dup-in-B %ld)\n",
           bconfigs, bkept, bdupF, bdupB);
    printf("  max partners of one s: %lld ; total pair work: %.0f\n", maxpartners, pairwork);
    if (docheck) {
        long dup = 0;
        qsort(alltri, acnt, sizeof(Tri), cmpSides);
        for (long i = 1; i < acnt; i++)
            if (cmpSides(&alltri[i], &alltri[i-1]) == 0) {
                if (dup < 10) printf("  DUP: (%lld,%lld,%lld) s=%lld and s=%lld\n",
                    alltri[i].p1, alltri[i].p2, alltri[i].p3, alltri[i-1].s, alltri[i].s);
                dup++;
            }
        printf("  duplicate-triangle check: %ld emitted, %ld duplicates\n", acnt, dup);
    }
    return 0;
}
