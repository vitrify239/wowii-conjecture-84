# An independent proof of WOWII (Graffiti.pc) Conjecture 84

> **Priority.** Conjecture 84 was first proved by **Jonas J. Gebendorfer**: *Induced trees in graphs with a cut vertex: A proof of Written on the Wall II, Conjecture 84* (manuscript dated 28 October 2026). It was posted for review as [google-deepmind/formal-conjectures#7663](https://github.com/google-deepmind/formal-conjectures/issues/7663). A Lean 4 formalization of that proof was announced in the same issue on 3 November 2026 ([ProblemHunter/wowii84-lean](https://github.com/ProblemHunter/wowii84-lean), Palomar entry PALOMAR-2026-11-03-000005). The proof below was found independently, without knowledge of that work; see [LOG.md](LOG.md). It follows a similar overall route (smallest counterexample, a 2-connected core with pendant paths, radius-decreasing deletions), but it ends differently (Steps 4–5 below).

**Conjecture 84.** If $`G`$ is a connected graph with minimum degree $`\delta(G)\ge 1`$, then

```math
\mathrm{tree}(G)\;\ge\;\frac{2\mathrm{rad}(G)}{\delta(G)},
```

where $`\mathrm{tree}(G)`$ is the largest number of vertices of an induced subgraph of $`G`$ that is a tree.

Notation: $`d(\cdot,\cdot)`$ is distance in $`G`$ unless a subscript says otherwise. $`\mathrm{ecc}(v)=\max_u d(v,u)`$, $`r=\mathrm{rad}(G)=\min_v\mathrm{ecc}(v)`$ and $`\mathrm{diam}(G)=\max_v \mathrm{ecc}(v)`$. "Induced tree" and "induced path" mean that the vertex set induces a tree or a path.

## 0. Easy facts and the case $`\delta\ge 2`$

* **(F1)** A shortest path induces a path. Hence $`\mathrm{tree}(G)\ge \mathrm{diam}(G)+1`$.
* **(F2)** If $`H`$ is an induced subgraph of $`G`$, then $`\mathrm{tree}(G)\ge\mathrm{tree}(H)`$.
* **(F3)** A tree $`T`$ has $`\mathrm{diam}(T)\ge 2\mathrm{rad}(T)-1`$. Its centre lies in the middle of a longest path.

**Case $`\delta\ge 2`$.** By (F1), $`\mathrm{tree}(G)\ge\mathrm{diam}(G)+1\ge r+1>r\ge 2r/\delta`$.

So Conjecture 84 is equivalent to its case $`\delta=1`$, which is the following theorem.

> **Theorem A.** If $`G`$ is connected and has a vertex of degree $`1`$, then $`\mathrm{tree}(G)\ge 2\mathrm{rad}(G)`$.

The bound is tight: take an even cycle $`C_{2k}`$ with one pendant vertex. Its radius is $`k`$ and its largest induced tree has $`2k`$ vertices.

## 1. Two-geodesic lemma (Chung's step)

The following lemma is the key step of F. Chung's proof of the Erdős–Saks–Sós theorem: every connected graph has an induced path with at least $`2\mathrm{rad}-1`$ vertices.

> **Lemma 1.** Let $`G`$ be connected with $`r=\mathrm{rad}(G)\ge 2`$. Suppose $`c,t`$ are vertices with $`d(c,t)=r`$ and $`d(c,u)\le r-1`$ for every $`u\neq t`$. Let $`Y=(y_0=c,y_1,\dots,y_r=t)`$ be a geodesic. Then there is a geodesic $`W=(w_0=c,w_1,\dots,w_\beta)`$ with $`W\cap Y=\{c\}`$ such that one of the following holds:
> 1. $`W\cup Y`$ induces a path with $`\ge 2r-1`$ vertices; or
> 2. $`(W\cup Y)\setminus\{c\}`$ induces a path with exactly $`2r-1`$ vertices.
>
> In both cases the path contains $`y_1,\dots,y_r`$.

*Proof.* Since $`\mathrm{ecc}(y_2)\ge r`$, there is a vertex $`w`$ with $`d(y_2,w)\ge r`$. As $`d(y_2,t)=r-2`$, we have $`w\ne t`$. Put $`\beta=d(c,w)`$. Then $`\beta\le r-1`$, and $`\beta\ge d(y_2,w)-d(y_2,c)\ge r-2`$. Let $`W`$ be a geodesic from $`c`$ to $`w`$.

For $`j\ge 0`$ we have $`d(y_2,w_j)\ge d(y_2,w)-d(w_j,w)\ge r-(\beta-j)\ge j+1`$.

* **Shared vertices.** If $`w_j=y_i`$ with $`i,j\ge1`$, then $`i=j`$, because both equal the distance from $`c`$. Then $`j+1\le d(y_2,y_j)=|j-2|`$, which is impossible.
* **Cross edges.** Suppose $`w_j\sim y_i`$ with $`i,j\ge 1`$. Then $`|i-j|\le 1`$, again by distances from $`c`$, and $`r-\beta+j\le d(y_2,w_j)\le 1+|i-2|`$.
  * If $`i\ge2`$, then $`1+|i-2|=i-1\le j`$, which gives $`r\le\beta`$, a contradiction.
  * If $`i=1`$, then $`j\in\{1,2\}`$ and $`r-\beta+j\le 2`$, which forces $`j=1`$ and $`\beta=r-1`$.

There are no other chords, since $`Y`$ and $`W`$ are geodesics starting at $`c`$. Hence either $`W\cup Y`$ induces the path $`w_\beta\cdots w_1\,c\,y_1\cdots y_r`$, which has $`r+\beta+1\ge 2r-1`$ vertices, or the only extra edge is $`w_1y_1`$ and $`\beta=r-1`$. In the second case, deleting $`c`$ leaves the induced path $`w_{r-1}\cdots w_1y_1\cdots y_r`$ with $`2r-1`$ vertices. $`\square`$

## 2. Proof of Theorem A

Let $`G`$ be a counterexample with the fewest vertices, and let $`r=\mathrm{rad}(G)`$. Then $`\mathrm{tree}(G)\le 2r-1`$.

**Step 0.**
* By (F1), $`\mathrm{diam}(G)\le 2r-2`$.
* $`G`$ has at least 3 vertices, since $`K_2`$ satisfies the theorem.
* So $`\mathrm{diam}(G)\ge1`$, and therefore $`r\ge2`$.
* By (F3), $`G`$ is not a tree.

### Step 1: pendant-path replacement

> **Lemma 2.** Let $`x`$ be a cut vertex of a connected graph $`G`$. Let $`C_1,\dots,C_m`$ ($`m\ge2`$) be the components of $`G-x`$, with depths $`e_i=\max_{v\in C_i}d(x,v)`$ ordered so that $`e_1\ge e_2\ge\cdots`$. Let $`H=G[C_1\cup\{x\}]`$, and let $`G'`$ be $`H`$ with a new path $`x u_1\cdots u_{e_2}`$ attached at $`x`$. Then:
> * $`\mathrm{rad}(G')=\mathrm{rad}(G)`$;
> * $`\mathrm{tree}(G)\ge\mathrm{tree}(G')`$;
> * $`|G'|\le|G|`$, with equality iff $`m=2`$ and $`C_2\cup\{x\}`$ induces a path with end $`x`$.

*Proof.*

**Radius.** Any path between two vertices of $`H`$ that leaves $`H`$ passes through $`x`$ twice. So distances inside $`H`$ are the same in $`H`$, $`G`$ and $`G'`$. For $`y\in H`$ and $`v\in C_i`$ with $`i\ge2`$, we have $`d(y,v)=d(y,x)+d(x,v)`$. Hence

```math
\mathrm{ecc}_G(y)=\max\bigl(\mathrm{ecc}_H(y),\,d(y,x)+e_2\bigr)=\mathrm{ecc}_{G'}(y)\qquad(y\in H).
```

Vertices outside $`H`$ never beat $`x`$:
* For $`v\in C_i`$ with $`i\ge 2`$, $`\mathrm{ecc}_G(v)\ge d(v,x)+e_1>e_1=\mathrm{ecc}_G(x)`$.
* Likewise, $`\mathrm{ecc}_{G'}(u_j)\ge j+e_1>e_1=\mathrm{ecc}_{G'}(x)`$.

So both radii equal $`\min_{y\in H}\max(\mathrm{ecc}_H(y),d(y,x)+e_2)`$.

**Trees.** Let $`T'`$ be an induced tree of $`G'`$. Fix a geodesic $`x=v_0,v_1,\dots,v_{e_2}`$ into $`C_2`$. It is an induced path, and of its vertices only $`v_1`$ can be adjacent to $`x`$. Its vertices other than $`x`$ have no neighbours in $`H`$ other than $`x`$.
* If $`T'\subseteq H`$, then $`T'`$ is an induced tree of $`G`$.
* If $`T'\subseteq\{u_j\}`$, then $`|T'|\le e_2<e_2+1=|\{v_0,\dots,v_{e_2}\}|`$.
* Otherwise $`T'\ni x`$, and $`T'\cap\{u_j\}=\{u_1,\dots,u_s\}`$. Replacing $`u_1,\dots,u_s`$ by $`v_1,\dots,v_{e_2}`$ gives an induced tree of $`G`$ that is at least as large.

**Size.** $`|G|-|G'|=\sum_{i\ge2}|C_i|-e_2\ge |C_2|-e_2\ge 0`$. Equality forces $`m=2`$ and $`|C_2|=e_2`$. Then $`C_2`$ is exactly the geodesic $`v_1,\dots,v_{e_2}`$. A chord would shorten $`d(x,v_{e_2})`$, so it induces a path. $`\square`$

Apply Lemma 2 to $`G`$. The new graph $`G'`$ has a leaf $`u_{e_2}`$ and the same radius. If $`|G'|<|G|`$, minimality gives $`\mathrm{tree}(G)\ge\mathrm{tree}(G')\ge 2r`$, a contradiction. Hence:

> **(R)** For every cut vertex $`x`$ and every deepest component $`C_1`$ of $`G-x`$, the graph $`G-x`$ has exactly two components, and the other one together with $`x`$ induces a path ending at $`x`$.

### Step 2: structure

Since $`G`$ is not a tree, it has a block $`B`$ with $`|B|\ge3`$. This block is 2-connected and induced.

Every component of $`G-V(B)`$ attaches to $`B`$ at a single vertex, by maximality of the block. Let $`x\in B`$ be such an attachment vertex. Then $`x`$ is a cut vertex. Let $`C`$ be the component of $`G-x`$ that contains $`B-x`$; it is connected because $`B`$ is 2-connected. The set $`C\cup\{x\}\supseteq B`$ contains a cycle, so it cannot be the induced path in (R).

Consequently $`G-x`$ has exactly two components, $`C`$ and $`D_x`$, and $`D_x\cup\{x\}`$ induces a path $`x\,a_1(x)\cdots a_{k_x}(x)`$.
* If $`D_x`$ were at least as deep as $`C`$, then $`D_x`$ would be a deepest component, and (R) would force $`C\cup\{x\}`$ to be a path. That is impossible. So

```math
k_x\;<\;e(x):=\max_{u\in C}d(x,u).\qquad\text{(1)}
```

Thus $`G`$ is $`B`$ together with vertex-disjoint *pendant paths* $`D_x`$, one for each $`x`$ in a set $`X\subseteq B`$. We use the following facts:
* There are no other edges, and every vertex outside $`B`$ lies on some $`D_x`$.
* Put $`k_x=0`$ for $`x\notin X`$. Call $`t_x=a_{k_x}(x)`$ the *tip*.
* Geodesics between vertices of $`B`$ stay in $`B`$.
* $`d(a_j(x),u)=j+d(x,u)`$ for all $`u\notin D_x`$.
* The leaves of $`G`$ are exactly the tips, because vertices of $`B`$ have at least 2 neighbours in $`B`$. Hence $`X\neq\emptyset`$.

### Step 3: deletion

> **(D)** If $`u`$ is not a cut vertex and $`G-u`$ has a leaf, then $`\mathrm{rad}(G-u)\le r-1`$.

Otherwise, minimality and (F2) give $`\mathrm{tree}(G)\ge\mathrm{tree}(G-u)\ge2\mathrm{rad}(G-u)\ge2r`$.

In that case let $`c`$ be a centre of $`G-u`$. Then $`d(c,w)\le d_{G-u}(c,w)\le r-1`$ for all $`w\ne u`$. Since $`\mathrm{ecc}_G(c)\ge r`$, we get $`d(c,u)\ge r`$. Any neighbour of $`u`$ is within $`r-1`$ of $`c`$, so $`d(c,u)=r`$. In words: **$`u`$ is the unique vertex at distance $`r`$ from $`c`$.**

### Step 4: every vertex of $`B`$ carries a pendant path, i.e. $`X=B`$

Let $`v\in B\setminus X`$. Then $`v`$ is not a cut vertex, and $`G-v`$ still contains every tip, so it has a leaf. By (D) there is a vertex $`c`$ with $`d(c,v)=r`$ and $`d(c,w)\le r-1`$ for all $`w\ne v`$.

Every neighbour $`u`$ of $`v`$ lies in $`B`$ and has $`d(c,u)=r-1`$. Suppose some such $`u`$ were in $`X`$.
* If $`c\notin D_u`$, every path from $`c`$ to $`a_1(u)`$ passes through $`u`$. So $`d(c,a_1(u))=r`$ with $`a_1(u)\neq v`$, a contradiction.
* If $`c=a_j(u)`$ with $`j\ge1`$, then $`r=d(c,v)=j+1`$. Take $`z\in B\setminus\{u,v\}`$, which exists since $`|B|\ge3`$. Then $`d(c,z)=j+d(u,z)\ge r`$, a contradiction.

Hence all neighbours of vertices in $`B\setminus X`$ lie in $`B\setminus X`$. Since $`B`$ is connected and $`X\ne\emptyset`$, we get $`B\setminus X=\emptyset`$.

### Step 5: the final contradiction

Fix $`x\in B=X`$, with $`k=k_x\ge1`$ and tip $`t=t_x`$. Because $`|B|\ge3`$, $`G-t`$ has other tips, so it has a leaf. The vertex $`t`$ is a leaf, so it is not a cut vertex. By (D) there is a vertex $`c`$ with $`d(c,t)=r`$ and $`d(c,u)\le r-1`$ for all $`u\ne t`$.

**$`c\in B`$.**
* Suppose $`c=a_j(x)`$ with $`1\le j<k`$. Then $`r=d(c,t)=k-j`$. Every $`u\in C`$ (notation of Step 2) has $`j+d(x,u)=d(c,u)\le r-1`$. So $`e(x)\le r-1-j<k`$, which contradicts (1).
* Suppose $`c=a_j(y)`$ with $`y\ne x`$ and $`j\ge1`$. Put $`c'=a_{j-1}(y)`$, so $`c'=y`$ if $`j=1`$.
  * For vertices $`u`$ outside $`\{a_j(y),\dots,a_{k_y}(y)\}`$: $`d(c',u)=d(c,u)-1\le r-1`$.
  * Every $`u\notin D_y\cup\{y\}`$ satisfies $`j+d(y,u)=d(c,u)\le r`$. So $`e(y)\le r-j`$, and by (1), $`k_y\le r-j-1`$.
  * For the remaining vertices $`a_i(y)`$ with $`i\ge j`$: $`d(c',a_i(y))=i-j+1\le k_y-j+1\le r-2j\le r-2`$.

  So $`\mathrm{ecc}(c')\le r-1<\mathrm{rad}(G)`$, which is absurd.

Let $`\delta_0=d(c,x)`$. Then $`\delta_0+k=d(c,t)=r`$.

* **$`\delta_0=0`$.** Then $`c=x`$, $`k=r`$ and $`e(x)\le r-1<k`$. This contradicts (1).
* **$`\delta_0=1`$.** Then $`k=r-1`$. By (1) there is a $`u\in C`$ with $`d(x,u)\ge k+1=r`$. So $`d(t,u)=k+d(x,u)\ge 2r-1>\mathrm{diam}(G)`$, a contradiction.
* **$`\delta_0\ge2`$.** Let $`Y`$ be a geodesic $`c=y_0,\dots,y_{\delta_0}=x`$ in $`B`$ followed by $`a_1(x),\dots,a_k(x)=t`$. It is a geodesic from $`c`$ to $`t`$ of length $`r\ge2`$.
  * Lemma 1 gives an induced path $`P`$ with $`|P|\ge2r-1`$. It consists of $`Y`$ (or $`Y\setminus\{c\}`$) together with a geodesic $`W`$ from $`c`$ with $`W\cap Y=\{c\}`$, and it contains $`y_1,\dots,y_r`$.
  * Let $`x'=y_{\delta_0-1}`$. Then $`x'\in B\setminus\{c,x\}`$, so $`x'\in P`$. By Step 4, $`x'`$ carries a pendant path $`D_{x'}`$ with $`k_{x'}\ge1`$.
  * The vertices of $`D_{x'}`$ are adjacent only to each other and to $`x'`$. $`Y`$ avoids $`D_{x'}`$. If $`W`$ met $`D_{x'}`$, it would have to pass through $`x'\in Y\setminus\{c\}`$, which is impossible.
  * Hence $`P\cup D_{x'}`$ induces a tree with at least $`2r-1+k_{x'}\ge2r`$ vertices. This contradicts $`\mathrm{tree}(G)\le 2r-1`$.

Every case gives a contradiction, so no counterexample exists. $`\blacksquare`$

Theorem A together with the case $`\delta\ge2`$ proves Conjecture 84.

> **Corollary (Gebendorfer's form).** If $`G`$ has a cut vertex, then $`\mathrm{tree}(G)\ge2\mathrm{rad}(G)`$.
>
> *Proof.* Apply Lemma 2 at a cut vertex. The resulting graph $`G'`$ has a leaf and the same radius, and $`\mathrm{tree}(G)\ge\mathrm{tree}(G')`$. Now apply Theorem A to $`G'`$. $`\square`$

## 3. Computer checks (independent of the proof)

Code and outputs are in [`verification/`](verification/).

* **Exhaustive check of Conjecture 84 (`verify.c`, nauty `geng`):**
  * all connected graphs with $`n\le 9`$;
  * all connected graphs with $`n=10`$ and $`n=11`$ that have a leaf or satisfy $`\mathrm{diam}>\mathrm{rad}`$ (about $`6.5\times10^8`$ graphs at $`n=11`$);
  * every 10-vertex connected graph with a leaf added at each vertex.

  No counterexample was found.
* **The proof as an algorithm (`proofalg.py`).** The proof was turned into a recursive procedure that outputs an induced tree with $`\ge2r`$ vertices. Every case that the proof claims is impossible raises an assertion. It ran without an assertion failure on:
  * all connected graphs with a leaf for $`n\le9`$;
  * 6,000 random graphs with $`8`$–$`22`$ vertices;
  * 900 "core plus pendant paths" graphs, of which 92 reach Step 5;
  * all the graphs that survive Steps 0–4 (`stuck.c` lists them up to core size 8: $`C_4,C_6,C_8`$, the octahedron, $`Q_3`$ and $`K_8`$ minus a perfect matching, each with equal pendant paths).

## References

1. E. DeLaVina, *Written on the Wall II* (conjectures of Graffiti.pc), Conjecture 84. Formal statement: [`FormalConjectures/WrittenOnTheWallII/GraphConjecture84.lean`](https://github.com/google-deepmind/formal-conjectures/blob/main/FormalConjectures/WrittenOnTheWallII/GraphConjecture84.lean) in google-deepmind/formal-conjectures.
2. J. J. Gebendorfer, *Induced trees in graphs with a cut vertex: A proof of Written on the Wall II, Conjecture 84*, manuscript, 28 October 2026. Posted at [formal-conjectures#7663](https://github.com/google-deepmind/formal-conjectures/issues/7663). **First proof.**
3. ProblemHunter, Lean 4 formalization of [2]: [github.com/ProblemHunter/wowii84-lean](https://github.com/ProblemHunter/wowii84-lean), announced in [formal-conjectures#7663](https://github.com/google-deepmind/formal-conjectures/issues/7663), 3 November 2026.
4. P. Erdős, M. Saks, V. T. Sós, *Maximum induced trees in graphs*, J. Combin. Theory Ser. B **41** (1986) 61–79, Theorem 2.2. That paper credits the proof to F. Chung; our Lemma 1 is its key step. Lean formalization: [KitaKen1/wowii-graph-conjecture-31-lean](https://github.com/KitaKen1/wowii-graph-conjecture-31-lean).
5. O. Mehta, claimed proof: [ommehta0022/conjecture84-resolution](https://github.com/ommehta0022/conjecture84-resolution) and [formal-conjectures PR #7669](https://github.com/google-deepmind/formal-conjectures/pull/7669). Its case split ($`\delta\ge2`$ vs. $`\delta=1`$) and its tight example ($`C_{2k}`$ plus a leaf) were read during this work. Its leaf-case argument was not used, because it has gaps.
6. B. D. McKay and A. Piperno, *Practical graph isomorphism, II*, J. Symbolic Comput. **60** (2014) 94–112. The `geng` generator from nauty was used for the exhaustive checks.
