/* PE998 — independent cross-check implementation.
 *
 * Same two families as pe998.c, but the "Pythagorean partners" of s are obtained
 * from Euclid's parametrisation of ALL Pythagorean triples (no factorisation of
 * s^2, no divisor enumeration), and the whole partner table is built first.
 *
 * Usage: pe998alt n
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef long long ll;
typedef __int128 lll;

static ll isqrtll(ll x) {
    if (x < 0) return -1;
    ll r = (ll) sqrtl((long double) x);
    while (r > 0 && r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

int main(int argc, char **argv) {
    ll n = (argc > 1) ? atoll(argv[1]) : 400;

    /* pass 1: count partners t<=s per s ; pass 2: fill */
    int *cnt = calloc(n + 2, sizeof(int));
    for (int pass = 0; pass < 2; pass++) {
        static ll *flat = NULL; static ll *off = NULL;
        if (pass == 1) {
            off = malloc((size_t)(n + 2) * sizeof(ll));
            ll acc = 0;
            for (ll s = 0; s <= n + 1; s++) { off[s] = acc; if (s <= n) acc += cnt[s]; }
            flat = malloc((size_t) acc * sizeof(ll));
            for (ll s = 0; s <= n; s++) cnt[s] = 0;
            /* regenerate triples and store */
            for (ll m = 2; m * m <= 4 * n + 4; m++) {
                for (ll k = 1; k < m; k++) {
                    if (((m - k) & 1) == 0) continue;
                    if (gcdll(m, k) != 1) continue;
                    ll p = m * m - k * k, q = 2 * m * k;
                    ll lo = p < q ? p : q, hi = p < q ? q : p;   /* lo<=hi legs */
                    for (ll g = 1; g * hi <= n; g++) {
                        ll s = g * hi, t = g * lo;               /* t <= s */
                        flat[off[s] + cnt[s]++] = t;
                    }
                }
            }
            /* now run the enumeration */
            ll total = 0, fcount = 0, bkeptTotal = 0;
            ll *buf = malloc(4096 * sizeof(ll));
            for (ll s = 1; s <= n; s++) {
                int np = cnt[s];
                if (np <= 0) continue;
                for (int i = 0; i < np; i++) buf[i] = flat[off[s] + i];
                /* insertion sort */
                for (int i = 1; i < np; i++) { ll a = buf[i]; int j = i - 1; while (j >= 0 && buf[j] > a) { buf[j+1] = buf[j]; j--; } buf[j+1] = a; }
                ll s2 = s * s;
                for (int i = 0; i < np; i++) for (int j = i; j < np; j++) {
                    ll t1 = buf[i], t2 = buf[j];
                    if (t1 + t2 <= s && (s + t1) * (s + t2) >= 2 * s2) {
                        total += (t1 + t2) + isqrtll(s2 + t1 * t1) + isqrtll(s2 + t2 * t2);
                        fcount++;
                    }
                    ll A2 = (s - t1) * (s - t1) + (s - t2) * (s - t2);
                    ll A = isqrtll(A2);
                    if (A * A == A2 && t1 < s && t2 < s) {
                        ll x = t1, y = t2; int ok = 0;
                        if ((s + x) * (s + y) >= 2 * s2) ok = 1;
                        else {
                            lll p2 = s - y, q2 = s - x;
                            ok = (p2 * (lll)(s2 - y * y) + (lll)2 * s * q2 * y >= (lll) s * (s2 + y * y)) &&
                                 ((lll)2 * s * x * p2 + q2 * (lll)(s2 - x * x) >= (lll) s * (s2 + x * x));
                        }
                        if (ok) {
                            /* skip if it is also a flush triangle (same s) */
                            ll e1 = isqrtll(s2 + x * x), e2 = isqrtll(s2 + y * y);
                            ll sides[3] = {A, e1, e2};
                            for (int u = 0; u < 3; u++) for (int v = u + 1; v < 3; v++) if (sides[v] < sides[u]) { ll tt = sides[u]; sides[u] = sides[v]; sides[v] = tt; }
                            int isF = 0;
                            if (sides[0] <= s) {
                                ll r1 = isqrtll(sides[1]*sides[1] - s2), r2 = isqrtll(sides[2]*sides[2] - s2);
                                if (r1 > 0 && r2 > 0 && r1*r1 == sides[1]*sides[1]-s2 && r2*r2 == sides[2]*sides[2]-s2 && r1 + r2 == sides[0]) isF = 1;
                            }
                            if (!isF) { total += A + e1 + e2; bkeptTotal++; }
                        }
                    }
                }
            }
            printf("ALT T(%lld) = %lld   (flush %lld, balanced kept %lld)\n", n, total, fcount, bkeptTotal);
        } else {
            for (ll m = 2; m * m <= 4 * n + 4; m++) {
                for (ll k = 1; k < m; k++) {
                    if (((m - k) & 1) == 0) continue;
                    if (gcdll(m, k) != 1) continue;
                    ll p = m * m - k * k, q = 2 * m * k;
                    ll hi = p < q ? q : p;
                    for (ll g = 1; g * hi <= n; g++) cnt[g * hi]++;
                }
            }
        }
    }
    return 0;
}
