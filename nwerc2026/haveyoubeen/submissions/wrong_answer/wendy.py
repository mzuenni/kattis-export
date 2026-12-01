import re
s = input()
s = re.sub('[^NC]', '', s)
print(s.count('N') + s.count('C') - s.count("NC") + s.count("CN"))
