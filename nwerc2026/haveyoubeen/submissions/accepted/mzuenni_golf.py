s=input()
print(sum(a+b not in"NWERC"for a,b in zip("_"+s,s)))
