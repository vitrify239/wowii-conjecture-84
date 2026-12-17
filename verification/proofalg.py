"""Executable version of the proof: returns an induced tree with >= 2 rad(G) vertices
for every connected graph G with a vertex of degree 1, following the proof's case analysis.
Any case the proof claims impossible raises AssertionError."""
import networkx as nx, sys, random

def is_induced_tree(G, S):
    return len(S) > 0 and nx.is_tree(G.subgraph(S))

def has_leaf(G):
    return any(d == 1 for _, d in G.degree())

def find_tree(G, depth=0, stats=None):
    n = G.number_of_nodes()
    if n <= 2:
        return set(G.nodes())
    r = nx.radius(G); D = nx.diameter(G)
    # Step 0: diametral geodesic
    if D >= 2 * r - 1:
        stats['geodesic'] += 1
        u, v = max(((a, b) for a in G for b in G), key=lambda e: nx.shortest_path_length(G, *e)) if n < 0 else nx.periphery(G)[0], None
        ecc = nx.eccentricity(G, v=u)
        far = max(G, key=lambda z: nx.shortest_path_length(G, u, z))
        return set(nx.shortest_path(G, u, far))
    assert r >= 3, "r<=2 must be handled by the geodesic step"
    assert not nx.is_tree(G), "trees satisfy diam >= 2r-1"
    # Step 1: replacement at cut vertices
    for x in nx.articulation_points(G):
        H0 = G.copy(); H0.remove_node(x)
        comps = [set(c) for c in nx.connected_components(H0)]
        dx = nx.single_source_shortest_path_length(G, x)
        depth_of = [max(dx[v] for v in c) for c in comps]
        order = sorted(range(len(comps)), key=lambda i: -depth_of[i])
        C1 = comps[order[0]]; e2 = depth_of[order[1]]
        others = set().union(*(comps[i] for i in order[1:]))
        is_pendant_path = (len(comps) == 2 and len(others) == e2)
        if not is_pendant_path:
            # build G' = G[C1 + x] + path of length e2 at x
            Gp = G.subgraph(C1 | {x}).copy()
            newv = [('u', depth, i) for i in range(1, e2 + 1)]
            prev = x
            for w in newv:
                Gp.add_edge(prev, w); prev = w
            assert nx.radius(Gp) == r, "replacement must preserve radius"
            Tp = find_tree(Gp, depth + 1, stats)
            used = [w for w in newv if w in Tp]
            T = set(v for v in Tp if v not in newv)
            if used:
                if not T:  # tree entirely inside the new path
                    far = max(others, key=lambda v: dx[v])
                    T = set(nx.shortest_path(G, x, far))
                else:
                    far = max(comps[order[1]], key=lambda v: dx[v])
                    T |= set(nx.shortest_path(G, x, far))
            stats['replacement'] += 1
            return T
    # Step 2: structure B + pendant paths
    blocks = [set(b) for b in nx.biconnected_components(G) if len(b) >= 3]
    assert len(blocks) == 1, "exactly one non-bridge block expected"
    B = blocks[0]
    X = [x for x in B if G.degree(x) > len(set(G[x]) & B)]
    assert X, "a leaf forces a pendant path"
    # Step 3: deletion of non-cut vertices keeping a leaf
    cuts = set(nx.articulation_points(G))
    for v in G:
        if v in cuts: continue
        Gv = G.copy(); Gv.remove_node(v)
        if has_leaf(Gv) and nx.radius(Gv) >= r:
            stats['deletion'] += 1
            return find_tree(Gv, depth + 1, stats)
    # Step 4 claim: X = B
    assert set(X) == B, "proof claims every core vertex carries a pendant path"
    # pendant path data
    def pendant(x):
        nb = [y for y in G[x] if y not in B]
        assert len(nb) == 1
        path = [x, nb[0]]
        while G.degree(path[-1]) == 2:
            nxt = [y for y in G[path[-1]] if y != path[-2]][0]
            path.append(nxt)
        assert G.degree(path[-1]) == 1
        return path  # x, a1, ..., ak = tip
    # Step 5: Chung from each tip, centre chosen in B
    for x in B:
        P = pendant(x); t = P[-1]; k = len(P) - 1
        Gt = G.copy(); Gt.remove_node(t)
        assert nx.radius(Gt) <= r - 1, "tip must be a dropper"
        ecct = nx.eccentricity(Gt); rt = min(ecct.values())
        cands = [c for c in Gt if ecct[c] == rt and c in B]
        assert cands, "some centre of G - t lies in B"
        c = cands[0]
        dc = nx.single_source_shortest_path_length(G, c)
        assert dc[t] == r and all(dc[u] <= r - 1 for u in G if u != t)
        delta = dc[x]
        assert delta + k == r
        assert delta != 0, "delta = 0 contradicts k_x <= e(x)"
        if delta >= 2:
            Y = nx.shortest_path(G, c, t)
            assert Y[delta] == x
            y2 = Y[2]
            d2 = nx.single_source_shortest_path_length(G, y2)
            w = max(G, key=lambda z: d2[z]); assert d2[w] >= r
            W = nx.shortest_path(G, c, w); beta = len(W) - 1
            assert r - 2 <= beta <= r - 1
            S = set(Y) | set(W)
            if G.has_edge(Y[1], W[1]):
                assert beta == r - 1
                S.discard(c)
            assert is_induced_tree(G, S) and len(S) >= 2 * r - 1, "Chung path"
            xm = Y[delta - 1]; Pm = pendant(xm)
            S |= set(Pm[1:])
            assert is_induced_tree(G, S) and len(S) >= 2 * r, "Chung + extra pendant path"
            stats['chung+pendant'] += 1
            return S
        else:
            assert k == r - 1
    raise AssertionError("final case: all delta = 1 must be impossible for |B| >= 3")

def check(G, stats):
    r = nx.radius(G)
    T = find_tree(G, 0, stats)
    assert is_induced_tree(G, T), "output not an induced tree"
    assert len(T) >= 2 * r, ("output too small", len(T), r)

if __name__ == '__main__':
    import collections
    stats = collections.Counter()
    mode = sys.argv[1]
    if mode == 'stdin':
        for line in sys.stdin:
            G = nx.from_graph6_bytes(line.strip().encode())
            if G.number_of_nodes() >= 2 and has_leaf(G):
                check(G, stats); stats['graphs'] += 1
    else:
        seed, count, nmin, nmax = map(int, sys.argv[2:6]); random.seed(seed)
        while stats['graphs'] < count:
            n = random.randint(nmin, nmax)
            # random sparse connected graph with a leaf, plus random pendant paths and cycles
            G = nx.random_labeled_tree(n, seed=random.randrange(10**9)) if hasattr(nx,'random_labeled_tree') else nx.random_tree(n, seed=random.randrange(10**9))
            for _ in range(random.randint(0, n)):
                a, b = random.sample(range(n), 2); G.add_edge(a, b)
            if random.random() < 0.7:
                base = random.randrange(n); prev = base
                for j in range(random.randint(1, 4)):
                    G.add_edge(prev, n + j); prev = n + j
            if not has_leaf(G):
                G.add_edge(0, 'leaf')
            G = nx.convert_node_labels_to_integers(G)
            check(G, stats); stats['graphs'] += 1
    print(dict(stats))
