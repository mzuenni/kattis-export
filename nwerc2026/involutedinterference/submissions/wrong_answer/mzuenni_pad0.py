l,b=500,9
R=[f"{9850435775360690523:064b}",f"{4894424853108917028:064b}"]
a=input()
s=input()
if a[0] in "AB":
	r=R[a[0]!="A"]
	p=["xx00","x0x0"][a[0]!="A"]
	t=f"{r}{len(s):0{b}b}{s:0<{l-len(r)-b}}"
	print(*[p.replace("x",c) for c in t],sep="")
else:
	for r in R:
		for i in[0,1,2,3]:
			t=s[i::4][:l]
			t+=t
			j=t.find(r)
			if j>=0:
				k=int(t[j+len(r):j+len(r)+b],2)
				print(t[j+len(r)+b:j+len(r)+b+k])
				break
