s=input()
print(s.count("N")+s.count("CW")+s.count("CE")+s.count("CR")+s.count("CC"))
# s.count("CC") does not count overlapping strings
# => "CCC".count("CC") = 1 instead of 2
