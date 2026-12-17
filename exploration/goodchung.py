import sys, networkx as nx
st={'kernel':0,'fail':0,'fail_y1':0}
for line in sys.stdin:
    G=nx.from_graph6_bytes(line.strip().encode())
    ecc=nx.eccentricity(G); r=min(ecc.values()); Dm=max(ecc.values())
    if r<3 or Dm==r: continue
    D=dict(nx.all_pairs_shortest_path_length(G))
    for v in G:
        H=G.copy(); H.remove_node(v)
        if not nx.is_connected(H) or nx.radius(H)>=r: continue
        st['kernel']+=1
        good=False; good1=False
        cs=[c for c in G if c!=v and D[c][v]==r and all(D[c][u]<=r-1 for u in G if u!=v)]
        for c in cs:
            for Y in nx.all_shortest_paths(G,c,v):
                for s in (1,2):
                    ys=Y[s]
                    for w in G:
                        if D[ys][w]<r or w==v: continue
                        for W in nx.all_shortest_paths(G,c,w):
                            S=set(Y)|set(W)
                            if len(S)>=2*r and nx.is_tree(G.subgraph(S)):
                                good=True
                                if s==1: good1=True
                                break
                        if good1: break
                    if good1: break
                if good1: break
            if good1: break
        if not good: st['fail']+=1; print('fail',line.strip(),'v',v)
        if not good1: st['fail_y1']+=1
print(st)
