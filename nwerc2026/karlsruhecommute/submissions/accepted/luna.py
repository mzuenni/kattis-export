import sys,collections
def main():
 z=list(map(int,sys.stdin.buffer.read().split())); n,m,k=z[:3]; at=3; lines=[]; station=[[] for _ in range(n)]
 for li in range(m):
  t=z[at]; at+=1; v=[x-1 for x in z[at:at+t]]; at+=t; lines.append(v)
  for j,x in enumerate(v): station[x].append((li,j))
 # From a wake-up at index j, riding k stops follows a reflected walk.
 q=collections.deque(); seen=set(); first=[-1]*n; second=[False]*n
 for li,j in station[0]:
  for d in (-1,1):
   state=(li,j,d)
   if state not in seen: seen.add(state); q.append(state)
 while q:
  li,j,d=q.popleft(); v=lines[li]; length=len(v)
  if length==1: pos=j; direction=d
  else:
   period=2*(length-1)
   unfolded=j if d==1 else period-j
   unfolded=(unfolded+k)%period
   pos=unfolded if unfolded<length else period-unfolded
   direction=1 if unfolded<length-1 else -1
  x=v[pos]
  if x==n-1: print('possible'); return
  if first[x] == -1:
   first[x]=li
   # Continue the arriving line in its actual direction. Every other line
   # can be boarded in either direction from this awake station.
   choices=[(li,pos,direction)]
   for lj,p in station[x]:
    if lj!=li:
     choices.append((lj,p,-1)); choices.append((lj,p,1))
  else:
   choices=[(li,pos,direction)]
   if li!=first[x] and not second[x]:
    second[x]=True
    p=next(p for lj,p in station[x] if lj==first[x])
    choices.extend(((first[x],p,-1),(first[x],p,1)))
  for st in choices:
   if st not in seen: seen.add(st); q.append(st)
 print('impossible')
if __name__=='__main__': main()
