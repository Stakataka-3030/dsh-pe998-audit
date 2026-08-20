"""Structural enumeration of PE998 (slow O(n^2) partner search; validation only).

Flush family F(s,t1,t2): t1<=t2 both Pythagorean partners of s (s^2+t^2 square),
  t1+t2 <= s, (s+t1)(s+t2) >= 2 s^2.
Balanced family A(s,x,y): 0<x,y<s partners of s with (s-x)^2+(s-y)^2 square,
  plus interval-coverage optimality test (checked numerically+exactly here).
"""
import sys, math
from math import isqrt


def partners(s):
    """t with 0 < t <= s and s^2 + t^2 a perfect square"""
    out = []
    s2 = s * s
    for t in range(1, s + 1):
        v = s2 + t * t
        r = isqrt(v)
        if r * r == v:
            out.append(t)
    return out


def flush_hits(n):
    """yield (s, sorted triangle sides) for every optimal flush config"""
    for s in range(1, n + 1):
        P = partners(s)
        for i, t1 in enumerate(P):
            for t2 in P[i:]:
                if t1 + t2 > s:
                    continue
                if (s + t1) * (s + t2) < 2 * s * s:
                    continue
                d = t1 + t2
                B = isqrt(s * s + t1 * t1)
                C = isqrt(s * s + t2 * t2)
                yield (s, tuple(sorted((d, B, C))))


def balanced_configs(n):
    """yield (s,x,y) with 0<x,y<s, all three sides integral (before optimality test)"""
    for s in range(1, n + 1):
        P = [t for t in partners(s) if t < s]
        for i, x in enumerate(P):
            for y in P[i:]:
                v = (s - x) ** 2 + (s - y) ** 2
                r = isqrt(v)
                if r * r == v:
                    yield (s, x, y)


def balanced_optimal(s, x, y):
    """exact-ish check that min_theta f = s for config (0,0),(s,y),(x,s)"""
    import numpy as np
    A = math.hypot(s - x, s - y)
    a1 = 2 * math.atan2(y, s)          # term1 covers [0, a1]
    b1 = math.pi / 2 - 2 * math.atan2(x, s)  # term3 covers [b1, pi/2]
    if a1 >= b1 - 1e-15:
        return True
    # need term5 = (s-y)cos + (s-x)sin >= s on the whole gap [a1, b1]
    if A < s:
        return False
    phi = math.atan2(s - x, s - y)
    w = math.acos(min(1.0, s / A))
    lo, hi = phi - w, phi + w
    return lo <= a1 + 1e-15 and hi >= b1 - 1e-15


def T(n, report=False):
    tri = {}
    for s, t in flush_hits(n):
        key = t
        if key in tri:
            tri[key] = min(tri[key], s)
        else:
            tri[key] = s
    nflush = len(tri)
    nbal = 0
    for (s, x, y) in balanced_configs(n):
        if not balanced_optimal(s, x, y):
            continue
        sides = tuple(sorted((isqrt(s*s+x*x), isqrt(s*s+y*y), isqrt((s-x)**2+(s-y)**2))))
        nbal += 1
        if sides in tri:
            if report:
                print("BALANCED duplicate of flush:", s, x, y, sides, "flush s =", tri[sides])
            tri[sides] = min(tri[sides], s)
        else:
            if report:
                print("BALANCED new:", s, x, y, sides)
            tri[sides] = s
    total = sum(sum(k) for k, v in tri.items() if v <= n)
    if report:
        print("flush triangles: %d, balanced-optimal configs: %d, total tri: %d" % (nflush, nbal, len(tri)))
    return total, tri


if __name__ == "__main__":
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 400
    total, tri = T(n, report=True)
    print("T(%d) = %d  (%d triangles)" % (n, total, len(tri)))
    if len(sys.argv) > 2:
        # compare against brute list file
        ref = set()
        for line in open(sys.argv[2]):
            r, a, b, c = map(int, line.split()[:4])
            ref.add((r, a, b, c))
        mine = set((v, ) + k for k, v in tri.items())
        print("only in brute:", sorted(ref - mine)[:20])
        print("only in structural:", sorted(mine - ref)[:20])
        print("sizes", len(ref), len(mine))
