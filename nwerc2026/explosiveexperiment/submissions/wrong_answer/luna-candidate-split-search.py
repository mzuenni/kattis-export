import sys
def main():
 c,d,x,p=map(int,sys.stdin.buffer.read().split()); need=(x+p-1)//p
 # Distribute guaranteed slabs first. For a chosen split, give each target
 # enough dynamite to cover its remaining power deficit.
 cand={0,c}
 for t in (need//2, (need+1)//2, c//2, (c+1)//2, need, c-need):
  for q in range(t-3,t+4):
   if 0<=q<=c: cand.add(q)
 for a in sorted(cand):
  b=c-a
  da=max(0,(need-a+1)//2); db=max(0,(need-b+1)//2)
  if da+db<=d:
   print(a,da,b,db); return
if __name__=='__main__': main()
