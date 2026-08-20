"""Exactly verify banded candidates from brute2 and compute T(n) exactly."""
import sys
from exact import exact_min_square_int, exact_min_square_sq

fn = sys.argv[1]
n = int(sys.argv[2])
show = int(sys.argv[3]) if len(sys.argv) > 3 else 0

total = 0
hits = []
rej = []
for line in open(fn):
    parts = line.split()
    r, a, b, c = map(int, parts[:4])
    sd = float(parts[4])
    s = exact_min_square_int(a, b, c)
    if s is not None and s <= n:
        total += a + b + c
        hits.append((s, a, b, c))
        if s != r:
            print("MISMATCH double r=%d exact s=%d for (%d,%d,%d)" % (r, a, b, c, s))
    else:
        rej.append((r, a, b, c, sd, exact_min_square_sq(a, b, c)))

print("T(%d) = %d   (hits=%d, rejected=%d)" % (n, total, len(hits), len(rej)))
if show:
    print("--- rejected near-misses (double s vs exact s^2 = num/den) ---")
    for r in sorted(rej, key=lambda t: abs(t[3] - t[0]))[:show]:
        print(r)
