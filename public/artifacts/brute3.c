/* PE998 validation: brute force over a band of longest sides.
   Dumps every Heronian triangle with clo<=c<=chi whose minimal enclosing square
   is within `band` of an integer r (<= n). Exact verification happens in Python.
   Usage: brute3 clo chi n band outfile                                        */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static long long isqrtll(long long x) {
    if (x < 0) return -1;
    long long r = (long long) sqrtl((long double) x);
    while (r > 0 && r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

/* integer sqrt for __int128 (values here < 2^100) */
static __int128 isqrt128(__int128 x) {
    if (x < 0) return -1;
    __int128 r = (__int128) sqrtl((long double) x);
    while (r > 0 && r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static double minsq(double px, double py, double c) {
    double U[6][2];
    double v[3][2] = {{c, 0.0}, {px - c, py}, {-px, -py}};
    for (int i = 0; i < 3; i++) {
        U[2*i][0] = v[i][0];   U[2*i][1] = v[i][1];
        U[2*i+1][0] = -v[i][1]; U[2*i+1][1] = v[i][0];
    }
    double best = 1e300;
    for (int i = 0; i < 6; i++)
        for (int j = i + 1; j < 6; j++)
            for (int sg = 0; sg < 2; sg++) {
                double dx = U[i][0] - (sg ? -U[j][0] : U[j][0]);
                double dy = U[i][1] - (sg ? -U[j][1] : U[j][1]);
                double nn = sqrt(dx * dx + dy * dy);
                if (nn < 1e-9) continue;
                double ex = -dy / nn, ey = dx / nn, m = 0.0;
                for (int k = 0; k < 6; k++) {
                    double t = fabs(U[k][0] * ex + U[k][1] * ey);
                    if (t > m) m = t;
                }
                if (m < best) best = m;
            }
    return best;
}

int main(int argc, char **argv) {
    long long clo = atoll(argv[1]), chi = atoll(argv[2]), n = atoll(argv[3]);
    double band = atof(argv[4]);
    FILE *out = fopen(argv[5], "w");
    long long heronCount = 0, dumped = 0;
    for (long long c = clo; c <= chi; c++) {
        for (long long b = 1; b <= c; b++) {
            long long alo = c - b + 1; if (alo < 1) alo = 1;
            for (long long a = alo; a <= b; a++) {
                long long p = a + b + c;
                __int128 s16 = (__int128) p * (b + c - a) * (a + c - b) * (a + b - c);
                __int128 r4x = isqrt128(s16);
                if (r4x * r4x != s16) continue;
                long long r4 = (long long) r4x;   /* = 4*Area, fits (<= 2*c^2) */
                heronCount++;
                double px = (double)(b*b + c*c - a*a) / (2.0 * (double) c);
                double py = (double) r4 / (2.0 * (double) c);
                double s = minsq(px, py, (double) c);
                long long r = (long long) llround(s);
                if (r >= 1 && r <= n && fabs(s - (double) r) < band) {
                    fprintf(out, "%lld %lld %lld %lld %.17g\n", r, a, b, c, s);
                    dumped++;
                }
            }
        }
    }
    fclose(out);
    printf("c in [%lld,%lld] heronian=%lld dumped=%lld\n", clo, chi, heronCount, dumped);
    return 0;
}
