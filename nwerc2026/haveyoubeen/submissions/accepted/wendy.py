import re
s = input()
print(len(re.findall('[NC]', s)) - len(re.findall('N[^NC]+C', s)) + len(re.findall('C[^NC]+N', s)))