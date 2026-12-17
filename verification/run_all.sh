#!/bin/bash
# Reproduce the computer checks. Needs gcc, Python 3 with networkx, and nauty (geng; Debian/Ubuntu: apt install nauty, binary nauty-geng).
set -e
cd "$(dirname "$0")"
GENG=$(command -v nauty-geng || command -v geng)
gcc -O2 -o c84 c84.c && gcc -O2 -o verify verify.c && gcc -O2 -o stuck stuck.c
mkdir -p out
# 1. Conjecture 84 itself, every connected graph with 2..9 vertices
for k in 2 3 4 5 6 7 8 9; do echo -n "n=$k: "; $GENG -cq $k | ./c84 2>&1; done | tee out/c84_n2-9.txt
# 2. n=10 and n=11: every connected graph with a leaf or diam > rad must have an induced tree on 2*rad vertices
$GENG -cq 10 | ./verify 0 2>&1 | tee out/verify_n10_all.txt
$GENG -cq 10 | ./verify 1 2>&1 | tee out/verify_n11_leaf_added.txt
# (slow: about 650 million graphs; split with res/mod, e.g. "$GENG -cq 11 0/4")
# $GENG -cq 11 | ./verify 0 2>&1 | tee out/verify_n11_all.txt
# 3. The proof run as an algorithm
for k in 2 3 4 5 6 7 8 9; do $GENG -cq $k | python3 proofalg.py stdin; done
python3 proofalg.py random 1 3000 8 16
python3 pass_test.py
python3 struct_test.py 1 300
# 4. Graphs that survive Steps 0-4 of the proof (core size up to 7, pendant lengths up to 4)
for nb in 3 4 5 6 7; do $GENG -Cq $nb | ./stuck 4 20; done
