import sys, networkx as nx
st={'inst':0,'V1fail':0,'V2fail':0}
for line in sys.stdin:
    G=nx.from_graph6_bytes(line.strip().encode()); n=G.number_of_nodes()
    if n<3: continue
    ecc=nx.eccentricity(G); r=min(ecc.values())
    if r<3: continue
    D=dict(nx.all_pairs_shortest_path_length(G))
    for l in G:
        if G.degree(l)!=1: continue
        H=G.copy(); H.remove_node(l)
        if nx.radius(H)>=r: continue
        st['inst']+=1
        cs=[c for c in G if c!=l and D[c][l]==r and all(D[c][u]<=r-1 for u in G if u!=l)]
        v1=False; v2=True
        for c in cs:
            okc=False
            for Y in nx.all_shortest_paths(G,c,l):
                y1=Y[1]; okY=False
                for w in G:
                    if D[y1][w]!=r: continue
                    for W in nx.all_shortest_paths(G,c,w):
                        S=set(Y)|set(W)
                        if len(S)==2*r and nx.is_tree(G.subgraph(S)): okY=True;break
                    if okY: break
                if okY: v1=True; okc=True
                else: v2=False
        if not v1: st['V1fail']+=1; print('V1 fail',line.strip(),l)
        if not v2: st['V2fail']+=1
print(st)
