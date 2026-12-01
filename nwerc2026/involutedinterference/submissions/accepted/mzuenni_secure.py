import hashlib

l,b,d=500,9,64
R=["9850435775360690523",f"4894424853108917028"]

# using just secret bits as marker is insecure, since those could be
# replayed to us. If we hash them with the message we do not reveal
# our secret but decoding this now takes O(n^2) instead of O(n)
def digest(m):
	bytes=hashlib.sha256(m.encode()).digest()
	bits=''.join(f'{byte:08b}' for byte in bytes)
	return bits[:d]

a=input()
s=input()
if a[0] in "AB":
	r=R[a[0]!="A"]
	p=["xx00","x0x0"][a[0]!="A"]
	t=f"{digest(r+s)}{len(s):0{b}b}{s:0<{l-d-b}}"
	print(*[p.replace("x",c) for c in t], sep="")
else:
	for r in R:
		found=False
		for i in[0,1,2,3]:
			t=s[i::4][:l]
			t+=t
			for j in range(l):
				k=int(t[j+d:j+d+b],2)
				m=t[j+d+b:j+d+b+k]
				if digest(r+m)==t[j:j+d]:
					print(m)
					found=True
					break
			if found:
				break
		assert found
