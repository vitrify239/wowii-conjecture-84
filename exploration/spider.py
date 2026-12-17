import sys, networkx as nx, itertools
def induced_tree(G,S):
    H=G.subgraph(S); return nx.is_tree(H)
def geodesics(G,a,b):
    return list(nx.all_shortest_paths(G,a,b))
def induced_paths_from(G,c,forbid,maxlen):
    # all induced paths starting at c (as lists), avoiding forbid, vertices after c
    out=[]
    def rec(path,S):
        out.append(path[:])
        if len(path)>maxlen: return
        last=path[-1]
        for u in G[last]:
            if u in S or u in forbid: continue
            # u adjacent only to last within path
            if any(G.has_edge(u,x) for x in path[:-1]): continue
            path.append(u); S.add(u); rec(path,S); path.pop(); S.discard(u)
    rec([c],{c}); return out
stats={'graphs':0,'exists_fail':0,'forall_fail':0}
for line in sys.stdin:
    G=nx.from_graph6_bytes(line.strip().encode())
    ecc=nx.eccentricity(G); r=min(ecc.values()); D=max(ecc.values())
    if D==r or r<3: continue
    stats['graphs']+=1
    found_any=False; forall_ok=True; bad=None
    for c in G:
        if ecc[c]!=r: continue
        for b in G[c]:
            if ecc[b]!=r+1: continue
            dist_b=nx.single_source_shortest_path_length(G,b)
            for z in [v for v in G if dist_b[v]==r+1]:
                for Y in geodesics(G,c,z):
                    base=set(Y)|{b}
                    ok=False
                    for Q in induced_paths_from(G,c,set(Y[1:])|{b},2*r):
                        T=base|set(Q)
                        if len(T)>=2*r and induced_tree(G,T): ok=True;break
                        T2=set(Y)|set(Q)
                        if len(T2)>=2*r and induced_tree(G,T2): ok=True;break
                    if ok: found_any=True
                    else:
                        forall_ok=False; bad=(c,b,z,Y)
    if not found_any: stats['exists_fail']+=1; print('EXISTS FAIL',line.strip())
    if not forall_ok:
        stats['forall_fail']+=1
        if stats['forall_fail']<=3: print('forall fail',line.strip(),bad)
print(stats)
