import networkx as nx, collections, random, sys
from proofalg import check
random.seed(int(sys.argv[1])); st=collections.Counter()
for it in range(int(sys.argv[2])):
    nb=random.randint(5,10)
    kind=random.random()
    if kind<0.3: B=nx.cycle_graph(nb)
    elif kind<0.6:
        B=nx.cycle_graph(nb)
        for _ in range(random.randint(1,3)):
            a,b=random.sample(range(nb),2); B.add_edge(a,b)
    else:
        d=random.choice([3,4]); 
        if nb*d%2: nb+=1
        B=nx.random_regular_graph(d,nb,seed=random.randrange(10**9))
        if not nx.is_biconnected(B): continue
    G=B.copy(); base=random.randint(1,3)
    for x in range(nb):
        k=base if random.random()<0.8 else random.randint(0,4)
        prev=x
        for j in range(k): G.add_edge(prev,(x,j)); prev=(x,j)
    if not any(d==1 for _,d in G.degree()): continue
    check(G,st); st['graphs']+=1
print(dict(st))
