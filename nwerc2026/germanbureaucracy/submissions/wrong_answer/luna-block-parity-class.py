import sys
def main():
 a=sys.stdin.buffer.read().decode().split(); h,w=map(int,a[:2]); g=a[2:]
 cnt=[0,0]
 for i in range(h):
  for j in range(w):
   if g[i][j]=='.': cnt[((i//2)+(j//2))&1]+=1
 r=max(range(2),key=lambda x:cnt[x])
 out=[]
 for i,row in enumerate(g):
  out.append(''.join('.' if ch=='.' and (((i//2)+(j//2))&1)==r else '#' for j,ch in enumerate(row)))
 print('\n'.join(out))
if __name__=='__main__': main()
