import sys
def main():
 a=sys.stdin.buffer.read().decode().split(); h,w=map(int,a[:2]); g=a[2:]
 cnt=[[0,0],[0,0]]
 for i in range(h):
  for j in range(w):
   if g[i][j]=='.': cnt[i&1][((i//2)+(j//2))&1]+=1
 r,c=max(((r,c) for r in range(2) for c in range(2)),key=lambda x:cnt[x[0]][x[1]])
 out=[]
 for i,row in enumerate(g):
  out.append(''.join('.' if ch=='.' and (i&1)==r and (((i//2)+(j//2))&1)==c else '#' for j,ch in enumerate(row)))
 print('\n'.join(out))
if __name__=='__main__': main()
