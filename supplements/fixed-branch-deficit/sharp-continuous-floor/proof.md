# A sharp continuous floor and the first five deficit components for the fixed branches $(p,6p-1)$ and $(p,6p+1)$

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
\inf_{\substack{A_0\le X\le 2^{40}\\ X\le t\le 2X}}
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

Let the auxiliary rational $\alpha=4556037/10^6$ be **slightly
larger** than $\alpha_*$; this is $\bar\alpha$ in §7. The main dyadic bands for $X$ are split
into 256 equal closed cells per octave up to $2^{35}$, and 128
thereafter, starting at $A_0$ on the first grid. For a parameter cell
$[A,B]$ it suffices to consider starts in $[A,2B]$. These meet only
the current and next octave, allowing a shared final endpoint.
For each intersected band $[2^j,2^{j+1}]$ use all covering start
bins $[u,u+g]$ from the grid below, truncating the index at the
last bin for the endpoint $2^{j+1}$.

| $j$ | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 39 | 40 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| $g$ | 2048 | 2048 | 4096 | 32768 | 65536 | 65536 | 131072 | 131072 | 262144 |

The fine counts for $j\ge35$ are aggregated to the indicated cover grid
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
integer prefix sums and finds 4,178 inconclusive rectangles among
4,080,862,568 tested rectangles. These are not counterexamples.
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
there are 80,440 start tests and 8,326,017 right-event tests, including
any repetitions. Grouping leaves 2,462 different interior counts.
Remove **only** the five specific triples $(c_i,p_i,q_i)$ in §7
from the comparison, not the counts $c_i$ as a class. For each $c_i$
the code finds the largest remaining distance separately; these are,
in the order of §7, 7269908, 7269810, 7267639, 7270220 and 7270350.
For every count the largest remaining distance passes the comparison
in §5 strictly above $\alpha$. The least right-edge count surplus over
the integer cutoff is 16. The five exceptional lower bounds are all
at least $\alpha_*$ by the separate root isolations. Thus every actual
ratio is strictly above $\alpha_*$, proving (1) and nonattainment.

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
all nine bands $32\le j\le40$, including the new top band.

For each band, $n$ is the number of fine bins including a right halo.
The raw entry in [bands.json](bands.json) is a SHA-256 digest
of $n$ consecutive pairs of little-endian unsigned 64-bit integers
(count, sum of offsets). In each merged bin with fine-bin width $g$
and constituent counts and sums $c_i,s_i$ indexed from 0, form
$(\sum c_i,\sum(s_i+igc_i))$. The verifier checks each merged
digest in [bands.json](bands.json). For $32\le j\le39$ those merged
digests are the corresponding historical
[count/offset SHA-256](../../../evidence/upper-cover.json)
at [commit 0cc06a72](https://github.com/SHIN09-git/prime-sign-correlations/blob/0cc06a72f318fa7d8bebf88282b322a0a70e550f/evidence/upper-cover.json),
including the halos. The $j=40$ band has no historical digest here;
its two new sieve outputs are compared directly. The computed totals include the halos too;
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


## 7. The complete onset law

The calculation gives more than a minimum. Let $\bar\alpha=4.556037$,
and index these event pairs in order of the critical coefficient,
**not** in order of height. Write $g_i=q_i-p_i$,
$Y_i=H^{-1}(g_i)$ and $\beta_i=c_i/\mu(Y_i)$. The first row is
the sharp event of (1).

| $i$ | $p_i$ | $q_i$ | $c_i$ | $g_i$ | $\beta_i$ (truncated) |
|---|---:|---:|---:|---:|---:|
| 0 | 9543624793 | 9550895093 | 66688 | 7270300 | 4.556013887069 |
| 1 | 9543624793 | 9550894963 | 66687 | 7270170 | 4.556014147964 |
| 2 | 9543616471 | 9550884151 | 66668 | 7267680 | 4.556029694684 |
| 3 | 9543624793 | 9550895191 | 66689 | 7270398 | 4.556030507149 |
| 4 | 9543624793 | 9550895309 | 66690 | 7270516 | 4.556036576546 |

**Pointwise theorem.** Throughout the range in (1), for every
$0\le\alpha\le\bar\alpha$ the following is exact, with reversed and
zero-length intervals interpreted as empty:

$$
\boxed{
[\alpha\mu(X)-P(t,H(X))]_+
=\sum_{i=0}^4 [\alpha\mu(X)-c_i]_+
  \mathbf1_{[p_i,q_i-H(X))}(t).
}
\tag{2}
$$

At any fixed height at most one term can contribute, so for **every**
$m>0$ we have

$$
\begin{aligned}
D_{\alpha,m}(X)
&=\frac1X\int_X^{2X}[\alpha\mu(X)-P(t,H(X))]_+^m\,dt\\
&=\sum_{i=0}^4\frac{(g_i-H(X))_+}{X}\,[\alpha\mu(X)-c_i]_+^m.
\end{aligned}
\tag{3}
$$

Here $D_\alpha=D_{\alpha,2}$. The only active heights of row $i$
are the open interval $\mu^{-1}(c_i/\alpha)<X<Y_i$ when $\alpha>\beta_i$;
use the increasing branch $X>e$ of $\mu$. Thus the number of connected
components in height is exactly the number of $\beta_i$ strictly
below $\alpha$.

**Proof.** The witness sieve and integer comparisons verify separately
for every row:

* $p_i,q_i$ are hits, with $c_i$ labels strictly between. There is no
  other hit within 45 units immediately after $p_i$ or before $q_i$.
* $\bar\alpha\mu(Y_i)<c_i+1$ and
  $\bar\alpha\mu(H^{-1}(g_i-45))<c_i$.
* $4771820000 < H^{-1}(g_i-45)<Y_i<4776000000<p_i$ and
  $p_i+45<2\cdot4771820000$.

See [witness.json](witness.json) for the event data and outward
brackets. The second bullet uses the one-label test in the root
isolation and the same integer comparison as §5 at $g_i-45$.
The five strips $g_i-45<H(X)<g_i$ are disjoint. Each nonzero term
of (2) lies in its strip. Its $t$ interval lies strictly inside
$[X,2X]$, and its window counts exactly $c_i$ labels by the first
bullet.

Conversely, suppose a deficit is positive. Sections 3–4 force the
second case of the event reduction and one of the five exceptional
pairs, so its auxiliary start is $p_i\le t$, with $H(X)<g_i$ and
$P(t,H(X))\ge c_i$. Since
$\alpha\mu(X)<\bar\alpha\mu(Y_i)<c_i+1$ for positive $\alpha$,
integer counts force equality. The right endpoint cannot reach
$q_i$: this would add at least one hit, while by definition of the
auxiliary start there is no lost hit in $(p_i,t]$. Thus
$t<q_i-H(X)$ and (2) follows including its endpoint conventions.

There is a sharp sense in which the list is indispensable. Using
only rows 0 through 3, (2)–(3) hold for all $\alpha\le\beta_4$
in the stated nonnegative range and fail for **every**
$\alpha>\beta_4$, even beyond the verification range. Indeed,
$g_4$ is the largest listed gap. Just below $Y_4$ the first four
terms all vanish, yet row 4 gives a strictly positive deficit on a
nonempty interval by its local witness. This is not a claim that no
further pairs arise above $\bar\alpha$.

## 8. Shape and order at each onset

Each nonempty component of (3) has a unique maximizing height.
Set $y=\log X$, $h(y)=e^{y/2}y^{3/2}$ and
$b(y)=\alpha y^{-1/2}-c_i e^{-y/2}$. On that component,

$$
\log D_{\alpha,m}
=\log(g_i-h(y))+(m/2-1)y+m\log b(y).
$$

Here $h''>0$, while $4b''(y)=3\alpha y^{-5/2}-c_i e^{-y/2}<0$
since $y>20$ and $3\alpha\mu(X)<3(c_i+1)<y^2 c_i$.
The two logged functions are positive and strictly concave, hence
their logarithms are strictly concave. The deficit vanishes at the
two ends, proving uniqueness.

As $\alpha=\beta_i+\epsilon$ with $\epsilon\downarrow0$, write

$$
a_i=\frac{\mu(Y_i)}{\beta_i\mu'(Y_i)},\qquad
K_{i,m}=\frac{H'(Y_i)a_i\mu(Y_i)^m}{Y_i}.
$$

In the scaled variable $v=(Y_i-X)/(a_i\epsilon)$, Taylor expansion of
(3) gives, uniformly for bounded $v$,

$$
D_{\beta_i+\epsilon,m}(Y_i-a_i\epsilon v)
=K_{i,m}\epsilon^{m+1}
   \left[v_+(1-v)_+^m+o(1)\right].
$$

Indeed the support of the new component has $0<v<1+O(\epsilon)$.
Consequently its peak has $v\to1/(m+1)$, with value asymptotic to
$K_{i,m}m^m\epsilon^{m+1}/(m+1)^{m+1}$, and its integral in $X$ is
asymptotic to $a_iK_{i,m}\epsilon^{m+2}/((m+1)(m+2))$.
In particular the mean-square peak turns on **cubically**, and its
integral in height turns on **quartically**. For $i>0$ these are local
statements about the new component, not the maximum over earlier ones.
