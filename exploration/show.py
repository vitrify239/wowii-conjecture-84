import sys, networkx as nx, itertools
for s in sys.argv[1:]:
    G=nx.from_graph6_bytes(s.encode())
    r=nx.radius(G); print(s,'n',G.number_of_nodes(),'rad',r,'ecc',nx.eccentricity(G))
    print(' edges',sorted(G.edges()))
    leaves=[v for v in G if G.degree(v)==1]
    best={}
    for k in range(G.number_of_nodes(),0,-1):
        for S in itertools.combinations(G.nodes(),k):
            H=G.subgraph(S)
            if nx.is_tree(H):
                for v in S:
                    best[v]=max(best.get(v,0),k)
    print(' leaves',leaves,'treeWith',{v:best[v] for v in leaves},'tree',max(best.values()))
