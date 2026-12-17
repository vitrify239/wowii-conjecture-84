# WOWII Conjecture 84: an independent re-proof

**Conjecture 84** (Graffiti.pc, *Written on the Wall II*). For every connected graph $G$ with minimum degree $\delta(G)\ge1$,
$$\operatorname{tree}(G)\;\ge\;\frac{2\operatorname{rad}(G)}{\delta(G)},$$
where $\operatorname{tree}(G)$ is the order of a largest induced tree.

**Status.** This conjecture was recently proved by **Jonas J. Gebendorfer**. His manuscript, dated 28 October 2026, was posted as [google-deepmind/formal-conjectures#7663](https://github.com/google-deepmind/formal-conjectures/issues/7663). A Lean 4 formalization of his proof was announced there on 3 November 2026 ([ProblemHunter/wowii84-lean](https://github.com/ProblemHunter/wowii84-lean)).

This repository gives a **second, independently found proof**. It was produced by Claude (Anthropic) in a single session in December 2026, without knowledge of Gebendorfer's work. [LOG.md](LOG.md) documents how it was found and checks the provenance.

## The result

* For $\delta\ge2$, a longest shortest path already gives $\operatorname{tree}\ge\operatorname{diam}+1>2\operatorname{rad}/\delta$.
* The real content is the leaf case:

> **Theorem A.** If $G$ is connected and has a vertex of degree 1, then $\operatorname{tree}(G)\ge2\operatorname{rad}(G)$.

Theorem A is tight, for example for $C_{2k}$ with one pendant vertex. Together with the pendant-path replacement lemma it also gives Gebendorfer's form: *if $G$ has a cut vertex, then $\operatorname{tree}(G)\ge2\operatorname{rad}(G)$.*

**Proof outline** (full proof in [PROOF.md](PROOF.md)). Take a smallest counterexample. Then:
1. Replacing the shallower branches at a cut vertex by a single path keeps the radius and never makes $\operatorname{tree}$ bigger. So $G$ is a 2-connected core with pendant paths.
2. Deleting a non-cut vertex must lower the radius. So each such vertex is the unique farthest vertex from some centre.
3. This forces **every core vertex to carry a pendant path**.
4. Take the tip of any pendant path. Chung's two-geodesic argument (Erdős–Saks–Sós 1986, Thm 2.2) gives an induced path on $2r-1$ vertices. That path passes through a core vertex whose own pendant path can be attached, giving $2r$ vertices.

The overall route matches Gebendorfer's as described in his issue, but the ending is different. We do not need equal pendant lengths; one pendant path at the right core vertex is enough.

## Repository contents

| Path | Contents |
|---|---|
| [PROOF.md](PROOF.md) | The full proof, with references. |
| [LOG.md](LOG.md) | Research log: timeline, dead ends, the computer checks, and the priority / provenance audit. |
| [`verification/`](verification/) | Exhaustive checkers (C, using nauty `geng`); the proof run as an algorithm that asserts every case the proof rules out (`proofalg.py`); outputs in `results/`; `run_all.sh` to reproduce. |
| [`exploration/`](exploration/) | Scripts used to test conjectured lemmas along the way. Most are dead ends, kept for the record. |

**Computer checks** (no counterexample found):
* Conjecture 84 on all connected graphs up to 9 vertices.
* The leaf / $\operatorname{diam}>\operatorname{rad}$ form on all connected graphs with 10 and 11 vertices (about $6.5\times10^8$ graphs at 11 vertices).
* The proof-as-algorithm on all leaf graphs up to 9 vertices, plus several thousand random and structured larger graphs.

## Caveats

* This proof has **not** been formalized in Lean, and no one else has reviewed it.
* We have read only the summary of Gebendorfer's manuscript in issue #7663, not the manuscript itself.

## References

1. E. DeLaVina, *Written on the Wall II*, Conjecture 84; formal statement in [google-deepmind/formal-conjectures](https://github.com/google-deepmind/formal-conjectures/blob/main/FormalConjectures/WrittenOnTheWallII/GraphConjecture84.lean).
2. J. J. Gebendorfer, *Induced trees in graphs with a cut vertex: A proof of Written on the Wall II, Conjecture 84*, manuscript, 28 Oct 2026, [formal-conjectures#7663](https://github.com/google-deepmind/formal-conjectures/issues/7663).
3. ProblemHunter, Lean 4 formalization of [2], [github.com/ProblemHunter/wowii84-lean](https://github.com/ProblemHunter/wowii84-lean).
4. P. Erdős, M. Saks, V. T. Sós, *Maximum induced trees in graphs*, J. Combin. Theory Ser. B 41 (1986) 61–79 (Theorem 2.2, proof credited to F. Chung). Lean formalization: [KitaKen1/wowii-graph-conjecture-31-lean](https://github.com/KitaKen1/wowii-graph-conjecture-31-lean).
5. O. Mehta, claimed proof, [ommehta0022/conjecture84-resolution](https://github.com/ommehta0022/conjecture84-resolution) and [formal-conjectures PR #7669](https://github.com/google-deepmind/formal-conjectures/pull/7669).
6. B. D. McKay, A. Piperno, *Practical graph isomorphism, II*, J. Symbolic Comput. 60 (2014) 94–112 (nauty / `geng`).

## License

* **Code:** everything in [`verification/`](verification/) and [`exploration/`](exploration/) is under the [MIT License](LICENSE).
* **Text and data:** the write-ups ([README.md](README.md), [PROOF.md](PROOF.md), [LOG.md](LOG.md)) and the outputs in [`verification/results/`](verification/results/) and [`exploration/`](exploration/) are under [Creative Commons Attribution 4.0 International](LICENSE-CC-BY-4.0.txt) (CC BY 4.0).
