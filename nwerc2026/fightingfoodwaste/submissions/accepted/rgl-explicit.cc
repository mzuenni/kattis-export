#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int fen[1<<20];

int solved(bool good){
  cout<<(good?"possible":"impossible")<<endl;
  return 0;
}

int main(){
  int n,k; cin>>n>>k;
  vector<int> v(n); for (auto &i: v) cin>>i;
  sort(v.begin(),v.end());

  for (int i=1; i<=n; i++){
    // every friday adds 0.5
    int fridays=max(0, (i-v[i-1])*2);
    if (fridays>i) return solved(false);
    if (fridays==0) continue;

    int cut=i-fridays+1;
    int val=0;
    for (int x=cut; x>0; x-=x&-x) val+=fen[x];

    int l=0, r=0;
    int sl=0, sr=0;
    for (int s=(1<<19); s>0; s>>=1){
      if (l+s<=i && sl+fen[l+s]>val) sl+=fen[l+=s];
      if (r+s<=i && sr+fen[r+s]>=val) sr+=fen[r+=s];
    }
    l++;

    for (int x=r+1; x<=n+1; x+=x&-x) fen[x]++;
    for (int x=i+1; x<=n+1; x+=x&-x) fen[x]--;
    for (int x=l; x<=n+1; x+=x&-x) fen[x]++;
    for (int x=l+r-cut+1; x<=n+1; x+=x&-x) fen[x]--;
  }
  return solved(fen[1]<=k);
}

