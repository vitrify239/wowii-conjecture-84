import sys, networkx as nx
st={'step2graphs':0,'fail':0}
for line in sys.stdin:
    G=nx.from_graph6_bytes(line.strip().encode()); n=G.number_of_nodes()
    leaves=[v for v in G if G.degree(v)==1]
    if not leaves or n<3: continue
    r=nx.radius(G)
    if r<2: continue
    D=dict(nx.all_pairs_shortest_path_length(G))
    cuts=set(nx.articulation_points(G))
    def dropper(v):
        H=G.copy(); H.remove_node(v); return nx.radius(H)<r
    for l in leaves:
        p=next(iter(G[l]))
        U=[v for v in G if v not in cuts and v!=l]
        if not all(dropper(v) for v in U): continue
        st['step2graphs']+=1
        ok=False
        for u in U:
            cs=[c for c in G if c!=u and D[c][u]==r and all(D[c][x]<=r-1 for x in G if x!=u)]
            for c in cs:
                for Y in nx.all_shortest_paths(G,c,u):
                    for s in (2,1):
                        for w in G:
                            if w==u or D[Y[s]][w]<r: continue
                            for W in nx.all_shortest_paths(G,c,w):
                                S=set(Y)|set(W)
                                for T in (S, S-{c}):
                                    if not nx.is_tree(G.subgraph(T)): continue
                                    if len(T)>=2*r or (p in T and l not in T and len(T)+1>=2*r): ok=True
                                if ok: break
                            if ok: break
                        if ok: break
                    if ok: break
                if ok: break
            if ok: break
        if not ok: st['fail']+=1; print('fail',line.strip(),'l',l)
print(st)
