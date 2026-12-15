# A sharp continuous floor for the fixed branches $(p,6p-1)$ and $(p,6p+1)$

## 1. A finite theorem

For each prime $p$ put one label at $p$ for each prime among $6p-1$
and $6p+1$. Write $P(t,h)$ for the number of labels in $(t,t+h]$,
**with multiplicity**. Let

$$
H(X)=\sqrt X(\log X)^{3/2},\qquad
\mu(X)=\sqrt{X/\log X},\qquad A_0=17\cdot2^{28}=4563402752 .
$$

In these definitions $X$ and $t$ may both be real, and $H(X)$ is
frozen as $t$ varies. Define

$$
p_*=9543624793,\qquad q_*=9550895093,\qquad
g_*=q_*-p_*=7270300,\qquad H(X_0)=g_*,
$$

where $X_0>1$ is unique. Then

$$
\boxed{\displaystyle
\inf_{\substack{A_0\le X\le 2^{39}\\ X\le t\le 2X}}
 \frac{P(t,H(X))}{\mu(X)}
=\frac{66688}{\mu(X_0)}=:\alpha_*.}
\tag{1}
$$

This is a finite computer-assisted theorem, with no prime-pair
heuristic or zero hypothesis. The infimum is **not attained**.
Outward rounded,

$$
\begin{aligned}
4774964494.19140279378871940635938387663302
 &< X_0 < 4774964494.19140279378871940635938387663303,\\
4.55601388706901762559995037
 &< \alpha_* <4.55601388706901762559995038.
\end{aligned}
$$

Thus $\alpha_*$ is also the **largest** coefficient for which

$$
D_\alpha(X)=X^{-1}\int_X^{2X}
[\alpha\mu(X)-P(t,H(X))]_+^2\,dt
$$

vanishes at every height in (1). The positive-measure assertion for
larger coefficients follows in §2.

This bridges the previously separate $4.5$ ranges in
[the fixed-branch notes](../README.md): note 7 ends at $A_0$,
and note 2 starts its higher range at $39728447488$.
The theorem does **not** settle what happens at all sufficiently
large heights.

## 2. Why the sharp value is approached from below in height

A direct integer sieve on $[p_*,q_*]$ and $[6p_*-1,6q_*+1]$
gives two labels at $p_*$, one at $q_*$ and exactly 66,688 labels
strictly between them. Only the interior ones count for $t=p_*$
and $g_*-1\le H(X)<g_*$. Moreover $X_0<p_*<2X_0$ with room to spare.
Consequently as $X\uparrow X_0$ at this fixed start, the ratio tends
to $\alpha_*$. At $X=X_0$ the right endpoint is included and the
count increases. This proves the upper bound on the infimum.

For any $\alpha>\alpha_*$ choose $X<X_0$ sufficiently close to $X_0$
that $66688<\alpha\mu(X)$ and $p_*<2X$. For all $t$ from $p_*$ up
to, but not including, $\min(2X,q_*-H(X))$ the count is at most
66,688. This interval has positive length, so $D_\alpha(X)>0$.
[The witness check](witness.json) does not by itself give the lower
bound over all other windows.

## 3. Coarse cover

Let the auxiliary rational $\alpha=4556014/10^6$ be **slightly
larger** than $\alpha_*$. The main dyadic bands for $X$ are split
into 256 equal closed cells per octave up to $2^{35}$, and 128
thereafter, starting at $A_0$ on the first grid. For a parameter cell
$[A,B]$ it suffices to consider starts in $[A,2B]$. These meet only
the current and next octave, allowing a shared final endpoint.
For each intersected band $[2^j,2^{j+1}]$ use all covering start
bins $[u,u+g]$ from the grid below, truncating the index at the
last bin for the endpoint $2^{j+1}$.

| $j$ | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 39 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| $g$ | 2048 | 2048 | 4096 | 32768 | 65536 | 65536 | 131072 | 131072 |

The fine counts for $j\ge35$ are aggregated to the historical grid
for the cover. Let $h_A\le\lfloor H(A)\rfloor$ be the integer lower
bound certified in §5, $d=\lfloor h_A/g\rfloor$.
Since $H,\mu$ are increasing here, and

$$
(u+g,u+dg]\ \subseteq\ (t,t+H(X)]
\quad (u\le t\le u+g,\ A\le X\le B),
$$

the sum of the $d-1$ whole-bin counts is a common lower bound.
For each start octave, the main bins are continued by a halo; the
code checks that the queried last index is available. There is no
wrap or extrapolation. The proof of (1) for this rectangle is
finished when this sum exceeds $\alpha\mu(B)$ by the integer test
of §5.

The program [verify.py](verify.py) performs this calculation with
integer prefix sums and finds 4,164 inconclusive rectangles among
3,539,797,225 tested rectangles. These are not counterexamples.
They all belong to the first octave and are processed as follows.

## 4. Exact event reduction for the unresolved rectangles

Fix an unresolved rectangle $[A,B]\times[u,v]$. For any admissible
$(X,t)$ let $m$ be the last distinct hit coordinate in $(u,t]$, or
$u$ if none. Moving the start left to $m$ loses no label at the left
edge and can only lose labels at the right edge, so

$$
P(t,H(X))\ge P(m,H(X)),\qquad
\max(A,\lfloor u/2\rfloor)\le X\le B .
$$

The artificial start $m$ need not itself lie in $[X,2X]$ for this
lower bound. Enumerate $u$ and all hit coordinates in $(u,\min(v,2B)]$.
Write $h_0$ for the lower integer bound on $H(\max(A,\lfloor u/2\rfloor))$,
and $h_B,\overline h_B$ for lower and upper integer bounds on
$\lfloor H(B)\rfloor$.

1. If the count at $m$ stays unchanged from $X$ to $B$, it is at
   least $P(m,h_B)$. The verifier checks $P(m,h_B)>\alpha\mu(B)$
   for every enumerated start.
2. Otherwise let $q$ be the first distinct hit beyond $m+H(X)$.
   Its integer distance $g'=q-m$ satisfies $h_0<g'\le\overline h_B$.
   Set $c=\#\{\text{labels strictly between }m\text{ and }q\}$.
   In this case $P(m,H(X))=c$ and $X<H^{-1}(g')$, hence
   $P(m,H(X))/\mu(X)>c/\mu(H^{-1}(g'))$ for positive $c$.

We may include infeasible extra events in step 2. For each fixed $c$
only the **largest distance** can minimize the resulting lower bound,
because $\mu$ and $H$ are strictly increasing. Distinct right coordinates
give strictly increasing counts for a fixed start; multiplicities enter
the counts, not the list of coordinates. Programs count with unsigned
byte weights in $\{0,1,2\}$ and signed 64-bit prefix sums. In particular
no zero-count event occurs.

The unresolved data are re-sieved on six merged ordinary integer
intervals, including the full images under $6n\pm1$. Across rectangles
there are 80,183 start tests and 8,295,456 right-event tests, including
any repetitions. Grouping leaves 2,462 different interior counts.
For $c=66688$ the largest distance is $7270300$ exactly.
For **every other** count the comparison in §5 gives a lower bound
strictly above $\alpha$. The least right-edge count surplus over the
integer cutoff is 16. Thus every actual ratio is strictly above
$\alpha_*$, proving (1) and nonattainment.

## 5. Exact comparisons

All analytic comparisons use fixed-point integer bounds, not binary
floating point. Put $S=10^{72}$, $N=86$. Reduce $x\ge1$ to
$x=2^e(1+z)/(1-z)$ with $0\le z\le1/3$ by taking the integer part
of $\log_2 x$ via bit length. Use the expansion

$$
2\operatorname{atanh} z=2\sum_{j=0}^{N-1}\frac{z^{2j+1}}{2j+1}+R,
\qquad
0\le R\le\frac{9}{4(2N+1)3^{2N+1}} .
$$

Starting from $\lfloor S z\rfloor$, multiply by $z^2$ with downward
integer rounding for each term. In units $1/S$ the successive power
errors are at most $1+1/9+\cdots=9/8$. With downward division by
$2j+1$, an allowance $6N$ units covers the doubled finite sum.
Add the upward-rounded tail. Use $z=1/3$ for $\log 2$ itself.

Let $a\le S\log x\le b$ be the resulting bounds at an integer endpoint.
Then the integer square roots of $\lfloor xa^3/S^3\rfloor$ and
$\lfloor xb^3/S^3\rfloor$ bound $\lfloor H(x)\rfloor$.
A count exceeding $\lfloor\sqrt{\alpha^2 x S/a}\rfloor$ is strictly
larger than $\alpha\mu(x)$. Rational bisection isolates $X_0$ by
comparing $X\log^3 X$ with $g_*^2$; a step fails explicitly if
the enclosure does not separate the values.

For a candidate $c,g'$ in §4 put $Y=H^{-1}(g')$ and let
$r/S>\sqrt{\alpha g'/c}$ by integer square root plus one unit.
The test performed is

$$
\log\left(\frac{g'^2 S^3}{r^3}\right)>r/S.
$$

This implies $(r/S)^3 e^{r/S}<g'^2=(\log Y)^3e^{\log Y}$,
so $\log Y>r/S$ and
$c/\mu(Y)=c(\log Y)^2/g'>\alpha$ as required.
The isolated value of $\alpha_*$ uses the same identity without
the auxiliary threshold.

## 6. Rebuilding the arithmetic input

[wheel.cpp](wheel.cpp) processes residues $r\bmod 210$ coprime
to 210 and retains exactly the partner signs also coprime to 210.
For $p=210m+r$, any divisor prime $\ell>7$ marks one progression in
$m$ for each of $6p,6p-1,6p+1$, solved by inverting 1260 modulo $\ell$.
Marking $6p$ detects precisely divisors of $p$ among these primes.
The base mark removes both signs; the partner marks remove their
respective sign only. Divisor primes are generated up to the square
root of the largest possible image. They are all smaller than every
tested base, so marking a prime as its own multiple cannot occur.
Advancing a segment by $s$ positions replaces each first unused
progression index $j\ge s$ by $j-s$. The two low bits of each surviving
byte give exactly the two hits. A set bit at a coordinate in the bin
$(u,u+g]$ contributes $(1,p-u)$ to that bin's output.

[odd.cpp](odd.cpp) instead uses $p=2v+1$, an Euler linear prime sieve,
and no modular inverse routine. For each divisor prime $\ell\ge5$,
$\ell^2\equiv1\bmod12$; thus $12v+b\equiv0\bmod\ell$ for $b=5,7$
has solution $v\equiv(\ell ((b\ell)\bmod12)-b)/12\bmod\ell$.
The base mark uses $v\equiv(\ell-1)/2$; the divisor 3 only affects
the base. An independent composite mask is decoded to counts and
offsets. The two generated binary streams agree byte for byte for
the three bands $j=32,33,34$ used at finer resolution than the
published bins. The command in the README also allows the second
sieve on all bands.

For each band, $n$ is the number of fine bins including a right halo.
The raw entry in [bands.json](bands.json) is a SHA-256 digest
of $n$ consecutive pairs of little-endian unsigned 64-bit integers
(count, sum of offsets). In each merged bin with fine-bin width $g$
and constituent counts and sums $c_i,s_i$ indexed from 0, form
$(\sum c_i,\sum(s_i+igc_i))$. The verifier checks each merged
digest against the corresponding historical
[count/offset SHA-256](../../../evidence/upper-cover.json)
at [commit 0cc06a72](https://github.com/SHIN09-git/prime-sign-correlations/blob/0cc06a72f318fa7d8bebf88282b322a0a70e550f/evidence/upper-cover.json),
including the halos. The computed totals include the halos too;
they are not disjoint prime-pair totals across bands.
Hashes check consistency, not primality by themselves.
Running the sieves is the arithmetic justification.

There is ample integer range: each fine bin has at most $2g$ labels
and offset sum at most $2g^2$. For these bands $2ng^2<2^{63}$,
and the corresponding grouped sums and all prefix counts also fit.
Sieve indices and products use the bounds checked in the C++ sources;
the fixed-point comparisons use unbounded Python integers.
[report.json](report.json) records the cover and re-sieved event counts.

The proof is finite, computational and not formalized. It does not
imply a uniform bound on all large heights, or a conjectured asymptotic
for the two prime-pair counts. The common-bin inclusion follows
[the earlier mean-deficit note, p. 6](../Fixed-Branch-Mean-Deficit.pdf);
the sharp part here uses the last possible right event for each
interior count and the one-sided limit at the exceptional distance.
