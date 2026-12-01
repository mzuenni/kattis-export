from itertools import pairwise
print(max((x2-x1)/(v1-v2) for (v1,x1),(v2,x2) in pairwise(sorted(tuple(map(int,l.split()[::-1])) for l in open(0).readlines()[1:])) if v1!=v2))