import networkx as nx, collections, sys
sys.setrecursionlimit(10000)
from proofalg import check
cases=[("C]",1),("C]",2),("C]",3),("EEh_",1),("EEh_",2),("E]~o",1),("E]~o",2),("G?qa`_",1),("G?zTb_",1),("G]~v~w",1)]
for g6,k in cases:
    B=nx.from_graph6_bytes(g6.encode()); G=B.copy(); nb=B.number_of_nodes()
    for x in range(nb):
        prev=x
        for j in range(k):
            G.add_edge(prev,(x,j)); prev=(x,j)
    st=collections.Counter(); check(G,st); print(g6,k,nx.radius(G),dict(st))
