a,b,x,p=map(int,input().split())
z=[b,min(x:=-(-x//p),2*b)][a>0]//2
y=max(a>0,x-2*z)
l=a-y+3*(b-z)<x  # Mutation: `3*` instead of `2*`
print(y+l,z-l,a-y-l,b-z+l)
