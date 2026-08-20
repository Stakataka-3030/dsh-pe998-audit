/* PE998: dump every Heronian triangle whose minimal enclosing square is within
   `band` of an integer r<=n (wide band; exact verification happens in Python).
   Usage: brute2 n band outfile                                              */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>

static long long isqrtll(long long x) {
    if (x < 0) return -1;
    long long r = (long long) sqrtl((long double) x);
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
    long long n = (argc > 1) ? atoll(argv[1]) : 400;
    double band = (argc > 2) ? atof(argv[2]) : 1e-3;
    const char *lf = (argc > 3) ? argv[3] : "cand.txt";
    FILE *out = fopen(lf, "w");
    long long cmax = (long long) (n * sqrt(2.0)) + 2;
    long long heronCount = 0, dumped = 0;
    for (long long c = 1; c <= cmax; c++) {
        for (long long b = 1; b <= c; b++) {
            long long alo = c - b + 1; if (alo < 1) alo = 1;
            for (long long a = alo; a <= b; a++) {
                long long p = a + b + c;
                long long s16 = p * (b + c - a) * (a + c - b) * (a + b - c);
                long long r4 = isqrtll(s16);
                if (r4 * r4 != s16) continue;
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
    printf("n=%lld heronian=%lld dumped=%lld\n", n, heronCount, dumped);
    return 0;
}
