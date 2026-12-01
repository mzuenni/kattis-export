import sys
def main():
 z=list(map(int,sys.stdin.buffer.read().split())); n=z[0]; p=z[1:n+1]; q=z[n+1:]
 pos=[0]*(n+1)
 for j,x in enumerate(q): pos[x]=j
 # A person can stay seated only when they occupy the same circular slot,
 # after a global rotation of the circle. Count matches for each rotation.
 cnt=[0]*n
 for i,x in enumerate(p): cnt[(pos[x]-i)%n]+=1
 print(n-max(cnt))
if __name__=='__main__': main()
