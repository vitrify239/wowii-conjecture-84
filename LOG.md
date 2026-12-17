# Research log

This proof was produced in one working session by Claude (an AI model from Anthropic), running as an agent in Claude Code. A human user directed the session. Times are UTC, taken from the session transcript.

We publish the log for two reasons. First, the proof is a **re-proof** of a result that had already been proved (see [Priority](#priority-and-what-was-known)). Second, the reader should be able to judge for themselves how independent it is. We do not publish the raw transcript, because it contains account details; this log summarizes it faithfully, dead ends included.

## Timeline

| Time (UTC) | Event |
|---|---|
| 2026-12-16 23:05 | The user asks Claude to pick an open problem it could reasonably attack and "one-shot" it. |
| 23:06–23:08 | Claude looks through the open entries in the [erdosproblems](https://github.com/teorth/erdosproblems) database and in google-deepmind/formal-conjectures. It picks **WOWII Conjecture 84**, $\operatorname{tree}(G)\ge 2\operatorname{rad}(G)/\delta(G)$, and writes a brute-force checker (`verification/c84.c`). |
| 23:08 | The user asks Claude to check that the conjecture is open. |
| 23:08–23:10 | **Status check.** formal-conjectures `main` (HEAD `e7cc25e`, 2026-12-16) tags `GraphConjecture84.lean` as `research open`. A web search turned up one claimed proof, O. Mehta's repository and PR #7669. Claude judged that claim gapped: it cites the Erdős–Saks–Sós theorem for something the theorem does not give, it assumes the leaf's neighbour lies in the tree, its Lean file has 3 `sorry`s, and it was only checked up to 7 vertices. Claude reported the conjecture as open. **That was incomplete:** Gebendorfer's proof (formal-conjectures issue #7663, 28 Oct 2026) and its Lean formalization did not appear in the search results. Claude could not list the repository's issues because the session had no GitHub API access to it. |
| 23:10 | The user: "Prove Conjecture 84". |
| 23:10–23:12 | Easy half: for $\delta\ge2$, a longest shortest path gives $\operatorname{tree}\ge\operatorname{diam}+1>2r/\delta$. So everything reduces to the leaf case, $\operatorname{tree}(G)\ge2\operatorname{rad}(G)$. Claude read the Erdős–Saks–Sós / Chung induced-path argument (via the Lean formalization of WOWII Conjecture 31 by KitaKen1) and planned to adapt it. |
| 23:11–23:37 | **Exploration by computer**, all on every connected graph up to 9 vertices. Scripts are in [`exploration/`](exploration/). Results are listed in the next section. |
| 23:37–23:41 | **Large exhaustive checks** (`verification/verify.c`). No counterexample (see below). |
| ~23:40–23:46 | **The key structural step was found.** Claude assembled the proof outline: smallest counterexample; the pendant-path replacement lemma (Lemma 2); the 2-connected core with pendant paths; radius-decreasing deletions; "every core vertex carries a pendant path"; then Chung's lemma plus one extra pendant path. Claude encoded it as an algorithm that asserts every "impossible" case (`verification/proofalg.py`). |
| 23:46 | The session's context window filled up and was automatically summarized. The work continued. |
| 23:46–00:05 | **Checking the proof.** `stuck.c` lists every core-plus-pendant-path graph that survives the proof's reductions. Only six cores survive, each with equal pendant lengths, and all of them are handled by the final step. `stuck2.c` showed the computer fact behind Step 4: if every core vertex without a pendant path were radius-decreasing, none could exist. The proof of Step 4 followed: such a vertex forces all its neighbours to lack a pendant path too. `proofalg.py` ran on all leaf graphs up to 9 vertices and on random and structured graphs with no assertion failure. |
| 2026-12-17 00:05 | `PROOF.md` written. |
| 01:29 | The user points out that the structure is very close to Gebendorfer's, and asks whether his work was used. |
| 01:29–01:33 | **Provenance audit.** Claude searched the full transcript, including the logs of sub-agents. Before that question, the name "Gebendorfer" had appeared once, in a citation inside formal-conjectures' file for the *unrelated* Conjecture 72. Issue #7663 had never appeared. A new search then found Gebendorfer's issue #7663. |
| 01:34 | The user asks to publish this as an independent re-proof, with citations. Claude read issue #7663 (manuscript of 28 Oct 2026; Lean formalization by ProblemHunter announced 3 Nov 2026) and wrote these files. |

## What was tried and failed (or was not needed)

These came from the exploration scripts, run on every connected graph up to 9 vertices unless stated.

- **Induced paths are not enough.** "A graph with a leaf has an induced *path* on $2r$ vertices" is false. The same goes for the weighted path version (first fails at 8 vertices, graph `G?`FE_`).
- **"Every leaf lies in an induced tree on $2r$ vertices" is false.** It holds only for *some* leaf.
- **Rooted versions fail.** "Every vertex is an endpoint of an induced path on $2r-1$ vertices" is false.
- **Some guesses hold up to 9 vertices but were not needed for the final proof:**
  - Graphs with $\operatorname{tree}=2r-1$ have no cut vertex.
  - Extremal graphs are self-centered.
  - "$\operatorname{diam}>\operatorname{rad}\Rightarrow\operatorname{tree}\ge2\operatorname{rad}$", which is stronger than Conjecture 84.
  - In a self-centered graph, every vertex is an endpoint of an induced path on $2r-1$ vertices.
- **A route through radius-critical graphs (Fajtlowicz's "ciliates") was abandoned.** Both of its required claims held up to 10 vertices, but the core-plus-pendant-path argument made them unnecessary.
- **Heuristic tree builders all fail on specific small graphs.** These were spiders at a boundary edge, a geodesic plus one branch, and Chung arms without rungs.

## Exhaustive computer checks

All checks use `nauty-geng` 2.8.8. Outputs are in [`verification/results/`](verification/results/).

| Check | Graphs | Counterexamples |
|---|---|---|
| Conjecture 84, all connected graphs, $n\le 9$ (`c84.c`) | 273,192 | 0 |
| $n=10$, every connected graph with a leaf or $\operatorname{diam}>\operatorname{rad}$ needs $\operatorname{tree}\ge2\operatorname{rad}$ (`verify.c`, mode 0) | 7,862,701 such graphs | 0 |
| $n=11$, every connected 10-vertex graph with a leaf added at each vertex (mode 1) | 117,165,710 | 0 |
| $n=11$, every connected graph with a leaf or $\operatorname{diam}>\operatorname{rad}$ (mode 0) | 648,932,823 such graphs | 0 |
| The proof as an algorithm (`proofalg.py`), all connected leaf graphs $n\le9$ | 63,308 at $n=9$ (and all smaller) | no assertion failure |
| `proofalg.py`, random graphs with 8–22 vertices | 6,000 | no assertion failure |
| `proofalg.py`, structured core-plus-pendant-path graphs | 899 (92 reach the final step) | no assertion failure |

`vneg.c` is a sanity check. It is the same checker asking for $2r+1$ instead of $2r$, and it correctly reports $C_6$ plus a leaf as a "counterexample".

## Priority and what was known

- **First proof:** J. J. Gebendorfer, manuscript dated 28 Oct 2026, posted as [formal-conjectures#7663](https://github.com/google-deepmind/formal-conjectures/issues/7663).
  - Main theorem: if $G$ has a cut vertex, then $\operatorname{tree}(G)\ge2\operatorname{rad}(G)$.
  - Outline as described in the issue: smallest counterexample; reduction to a 2-connected core with pendant paths; radius-decreasing deletions forcing equal positive pendant lengths; an induced path in the core.
  - Lean 4 formalization announced by ProblemHunter on 3 Nov 2026 ([wowii84-lean](https://github.com/ProblemHunter/wowii84-lean)).
  - As of 16 Dec 2026, formal-conjectures `main` still tags the conjecture `research open`.
- **This proof was found without access to that work.** It shares the overall route: smallest counterexample, the core-plus-pendant-path reduction, radius-decreasing deletions. That route is the natural one given the standard tools. The endgame differs:
  - we only show that every core vertex carries a pendant path, not that the lengths are equal;
  - we then extend Chung's $(2r-1)$-vertex path by the pendant path of the core vertex next to the attachment point.
  - We have not read Gebendorfer's manuscript itself, only the summary in the issue, so we cannot compare the proofs in detail.
- The proof here has **not** been formalized in Lean and has not been reviewed by anyone else.
