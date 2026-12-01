import sys
import random

def is_prime(n):
	for i in range(2, n):
		if n % i == 0:
			return False
		if i*i >= n:
			break
	return n > 1

input()
digits = ''.join(input().split())

for i in range(1000):
	l = random.randrange(len(digits), 14) - len(digits)
	tmp = random.choices(digits, k=l) + [*digits]
	random.shuffle(tmp)
	if tmp[0] == "0":
		continue
	tmp = "".join(tmp)
	if is_prime(int(tmp)):
		print(tmp)
		sys.exit(0)
print("impossible")
