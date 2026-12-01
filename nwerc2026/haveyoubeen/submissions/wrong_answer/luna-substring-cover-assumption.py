import sys
s=sys.stdin.readline().strip(); pat='NWERC'; n=len(s)
# A sticker can only start where its five visible characters match exactly.
starts=[i for i in range(n-4) if s[i:i+5]==pat]
reach=-1; ans=0; j=0
while reach<n-1:
 old=reach
 # At each step, use a matching sticker that extends coverage furthest.
 while j<len(starts) and starts[j]<=reach+1:
  if starts[j]+4>reach: reach=starts[j]+4
  j+=1
 if reach==old: break
 ans+=1
print(ans)
