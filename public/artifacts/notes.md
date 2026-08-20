# PE 998 — working notes

## Minimal bounding square of a triangle

For a convex set, the square bounding box at rotation angle θ has dimensions
w(θ) × w(θ+90°), where w(θ) = support width in direction θ.
Minimal enclosing square side:  s = min_θ max(w(θ), w(θ+90°)).

For a triangle, the projection span in direction e is
  w = max over the three side vectors v of |v·e|.
Hence with e1(θ)=(cosθ,sinθ), e2(θ)=(-sinθ,cosθ):

  f(θ) = max(w(θ), w(θ+90°)) = max over the SIX vectors
         { v1,v2,v3, v1^⊥, v2^⊥, v3^⊥ } of |u · e1(θ)|

and s = min_θ f(θ).  Equivalently f(θ)=max_i d_i·m(θ-ψ_i) with
m(x)=max(|cos x|,|sin x|) (period 90°), ψ_i = side directions mod 90°.

Consequences: c/√2 ≤ s ≤ c  (c = longest side).

## Local minima of f (=> shapes of optimal squares)

At a minimising θ*, either
 (A) w(θ*) = h(θ*) = s  ("balanced"): the triangle's bbox is a square.
     Pigeonhole ⇒ one vertex sits in a corner of the square:
     vertices (0,0), (s,y), (x,s) with 0≤x,y≤s.
 (B) w(θ*) > h(θ*): θ* must be a kink-minimum of w ⇒ some edge is
     perpendicular to e1 (i.e. flush with a square side), and then
     w(θ*) = altitude to that edge, h(θ*) = that edge's length.
     vertices (0,0), (0,d), (s,t) with 0 ≤ t ≤ d ≤ s, s = altitude.
     Local-min requires the altitude foot strictly inside: 0 < t < d.

## Integrality forces LATTICE coordinates

(B) sides d, √(s²+t²), √(s²+(d-t)²) integers, s integer
    ⇒ t+(d−t)=d rational and t−(d−t) = (B²−C²)/d rational ⇒ t rational
    ⇒ t² = B²−s² integer & t rational ⇒ t ∈ ℤ.
(A) x+y = (B²+C²−A²)/(2s) rational, x−y = (B²−C²)/(x+y) rational ⇒ x,y ∈ ℤ.

So: **integer minimal bounding square ⇒ the triangle has an integer-coordinate
placement in [0,s]² of type (A) or (B)**, and conversely such a placement
counts iff it really is the global minimum of f.

## Exact optimality criterion for the flush family

Config F(s,t1,t2): vertices (0,0), (0,d), (s,t1) with d = t1+t2, t1,t2 > 0, d ≤ s.
Sides d, B=√(s²+t1²), C=√(s²+t2²) — so t1,t2 must be "Pythagorean partners" of s.
The six projection functions on θ∈[0,90°] (c=cosθ, σ=sinθ) are
  d·σ,  s·c+t1·σ,  |s·c−t2·σ|,  d·c,  |s·σ−t1·c|,  t2·c+s·σ.
Terms 1,4 ≤ d ≤ s and terms 3,5 ≤ s, all with equality only at θ∈{0,90}. So
f(θ) ≥ s for all θ **iff** the two intervals
   s·c+t1·σ ≥ s  ⟺ θ ≤ 2·atan(t1/s)      and
   t2·c+s·σ ≥ s  ⟺ θ ≥ 90° − 2·atan(t2/s)
cover [0,90°], i.e. atan(t1/s) + atan(t2/s) ≥ 45°, i.e.

        **(s+t1)(s+t2) ≥ 2s²**      (⟺ s·d + t1·t2 ≥ s²)

Together with t1+t2 ≤ s this forces d ≥ 2(√2−1)s ≈ 0.828s: only "fat" triangles.

## Balanced family
Config A(s,x,y): (0,0),(s,y),(x,s), 0<x,y<s (x or y = s would give side s√2),
needs s²+x², s²+y², (s−x)²+(s−y)² all perfect squares.  x=0 (or y=0) degenerates
into the flush family with d=s.  Coverage condition uses the three functions
  s·c+y·σ ≥ s (θ ≤ 2atan(y/s)), x·c+s·σ ≥ s (θ ≥ 90−2atan(x/s)),
  (s−y)·c+(s−x)·σ ≥ s  (interval around atan((s−x)/(s−y)), needs A ≥ s).
Because cos(2atan(y/s)) = (s²−y²)/(s²+y²) etc., the coverage test is the exact
integer condition
  (s+x)(s+y) ≥ 2s²   OR   [ (s−y)(s²−y²) + 2s(s−x)y ≥ s(s²+y²)
                        AND  2sx(s−y) + (s−x)(s²−x²) ≥ s(s²+x²) ].

## Algorithm (pe998.c, 0.22 s for n = 10⁶)
For every s ≤ n list its Pythagorean partners t ∈ (0,s) — from the divisors m of
s² with s(√2−1) ≤ m < s and (s²/m − m) even, t = (s²/m − m)/2, hyp = (s²/m + m)/2
(≈ 2 per s on average, ≤ 233 for s ≤ 10⁶) — then test all partner pairs against
the two criteria above.  Triangles are counted once: for fixed s a flush pair
(t1≤t2) determines the sorted sides (d ≤ hyp1 ≤ hyp2) bijectively, and s itself is
unique per triangle because it *is* the minimum of f.  Balanced hits are deduped
and checked against the flush representation (0 collisions up to 10⁶).

## Results / verification
T(40) = 346, T(400) = 76402, T(2000) = 3237036   (all three given values ✓)
T(3000) = 8285354, T(10050) = 133716850, T(100003) = 25127288392
**T(10⁶) = [REDACTED]**   (2 526 466 flush + 5 749 balanced triangles)

Cross-checks performed
 1. brute.c / brute2.c: every integer triangle with c ≤ n√2, minimal square from
    30 exact crossing directions in double, Heronian pre-filter (provably lossless);
    exact.py then re-verifies each candidate in exact integer arithmetic
    (value² = M²/(D²·4c²)).  Full agreement at n = 40, 100, 400, 2000, 3000 —
    including the vicious near misses (21,23,24)→20.99999999965,
    (1597,1785,1786) and (55,61,62) which double precision alone accepts.
 2. brute3.c: complete brute force over bands of longest side, c ∈ [10⁴,10⁴+50]
    (40 triangles) and c ∈ [10⁵,10⁵+3] (5 triangles) — the structural enumeration
    reproduces both sets exactly (completeness at 25× and 50× the given data).
 3. pe998alt.c: independent implementation whose partner table comes from Euclid's
    triple parametrisation instead of divisors of s² — identical totals through 10⁶.
 4. sample_verify.py: exact integer re-verification of all 5749 balanced hits and
    1500 random flush hits at n = 10⁶ — 0 failures.
 5. duplicate-congruence check at n = 10⁶: 2 532 215 emitted, 0 duplicates.
