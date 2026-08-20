"""Exact (integer-arithmetic) minimal enclosing square for an integer triangle.

Place the triangle scaled by 2c:
   P1=(0,0), P2=(2c^2,0), P3=(b^2+c^2-a^2, 4A)   [4A = isqrt(16A^2)]
All coordinates integral (requires the triangle to be Heronian).

f(theta) = max_k |U_k . e(theta)| over the six vectors {v_k, v_k^perp}.
Its minimum is attained at a direction e perpendicular to some U_i -+ U_j,
where the value equals  max_k |cross(U_k, D)| / |D|.
So the exact minimum is   min_D  M_D / (|D| * 2c)   with M_D, |D|^2 integers.
"""
from math import isqrt, gcd


def heron4(a, b, c):
    """return 4*Area if the triangle is Heronian (and non degenerate), else None"""
    if a + b <= c:
        return None
    s16 = (a + b + c) * (b + c - a) * (a + c - b) * (a + b - c)
    r = isqrt(s16)
    if r * r != s16 or r == 0:
        return None
    return r


def exact_min_square_sq(a, b, c):
    """Return (num, den) with min_square^2 == num/den exactly (Heronian only)."""
    r4 = heron4(a, b, c)
    if r4 is None:
        return None
    P3 = (b * b + c * c - a * a, r4)
    P2 = (2 * c * c, 0)
    v = [(P2[0], P2[1]),
         (P3[0] - P2[0], P3[1] - P2[1]),
         (-P3[0], -P3[1])]
    U = []
    for (x, y) in v:
        U.append((x, y))
        U.append((-y, x))
    best = None  # (M^2, DD) representing value^2 = M^2/DD (before /(2c)^2)
    for i in range(6):
        for j in range(i + 1, 6):
            for sg in (1, -1):
                dx = U[i][0] - sg * U[j][0]
                dy = U[i][1] - sg * U[j][1]
                if dx == 0 and dy == 0:
                    continue
                DD = dx * dx + dy * dy
                M = 0
                for (ux, uy) in U:
                    t = abs(ux * dy - uy * dx)
                    if t > M:
                        M = t
                cand = (M * M, DD)
                if best is None or cand[0] * best[1] < best[0] * cand[1]:
                    best = cand
    num, DD = best
    den = DD * 4 * c * c
    g = gcd(num, den)
    return (num // g, den // g)


def exact_min_square_int(a, b, c):
    """Return integer s if the minimal enclosing square side is exactly the integer s, else None."""
    r = exact_min_square_sq(a, b, c)
    if r is None:
        return None
    num, den = r
    if den != 1:
        return None
    s = isqrt(num)
    return s if s * s == num else None


if __name__ == "__main__":
    import sys
    # quick self-checks
    print("(10,13,13):", exact_min_square_int(10, 13, 13))          # 12
    print("(39,41,50):", exact_min_square_int(39, 41, 50))          # 40
    print("(21,23,24):", exact_min_square_int(21, 23, 24))          # None (non-Heronian)
    print("(89,99,100):", exact_min_square_int(89, 99, 100))        # None
    print("(3,4,5):", exact_min_square_sq(3, 4, 5), exact_min_square_int(3, 4, 5))  # 256/17
