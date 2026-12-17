import sys, networkx as nx
def branches(G,Pi,maxlen):
    Ps=set(Pi); best=0
    # Q: induced path q1..qh, q1 adjacent to exactly one Pi vertex, others none; Q induced
    def rec(Q,S):
        nonlocal best
        best=max(best,len(Q))
        if len(Q)>=maxlen: return
        last=Q[-1]
        for u in G[last]:
            if u in S or u in Ps: continue
            if any(G.has_edge(u,x) for x in Pi): continue
            if any(G.has_edge(u,x) for x in Q[:-1]): continue
            Q.append(u); S.add(u); rec(Q,S); Q.pop(); S.discard(u)
    for q1 in G:
        if q1 in Ps: continue
        if sum(1 for x in Pi if G.has_edge(q1,x))==1: rec([q1],{q1})
    return best
stats={'graphs':0,'exists_fail':0,'forall_fail':0,'forall_b_fail':0}
for line in sys.stdin:
    G=nx.from_graph6_bytes(line.strip().encode())
    ecc=nx.eccentricity(G); r=min(ecc.values()); D=max(ecc.values())
    if D==r or r<2: continue
    stats['graphs']+=1
    anyok=False; allok=True; allb=True
    for b in G:
        if ecc[b]<=r: continue
        db=nx.single_source_shortest_path_length(G,b)
        for z in G:
            if db[z]!=ecc[b]: continue
            for Pi in nx.all_shortest_paths(G,b,z):
                need=2*r-len(Pi)
                ok = need<=0 or branches(G,Pi,need)>=need
                if ok: anyok=True
                else:
                    allok=False
                    if ecc[b]==D: allb=False
    if not anyok: stats['exists_fail']+=1; print('EXISTS FAIL',line.strip())
    if not allok: stats['forall_fail']+=1
    if not allb:
        stats['forall_b_fail']+=1
        if stats['forall_b_fail']<=3: print('periph forall fail',line.strip())
print(stats)
