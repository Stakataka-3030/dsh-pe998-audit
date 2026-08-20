"""Exactly verify a random sample of structural hits (dump file: s d u1 u2 tag)."""
import sys, random
from math import isqrt
from exact import exact_min_square_int, exact_min_square_sq, heron4

fn = sys.argv[1]
k = int(sys.argv[2]) if len(sys.argv) > 2 else 2000
onlytag = sys.argv[3] if len(sys.argv) > 3 else None

rows = []
for line in open(fn):
    p = line.split()
    s, a, b, c, tag = int(p[0]), int(p[1]), int(p[2]), int(p[3]), p[4]
    if onlytag and tag != onlytag:
        continue
    rows.append((s, a, b, c, tag))
print("rows:", len(rows))
random.seed(998)
sample = rows if len(rows) <= k else random.sample(rows, k)
bad = 0
for (s, a, b, c, tag) in sample:
    # sides must be a genuine triangle
    assert a + b > c and a <= b <= c, (s, a, b, c)
    got = exact_min_square_int(a, b, c)
    if got != s:
        bad += 1
        if bad < 10:
            print("BAD", tag, (s, a, b, c), "exact:", got, exact_min_square_sq(a, b, c))
print("verified %d sampled triangles (tag=%s), failures: %d" % (len(sample), onlytag, bad))
