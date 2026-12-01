#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace std;

int main(){
  int64_t n,k; cin>>n>>k;
  vector<int> v(n); for (auto &i: v) cin>>i;
  sort(v.begin(),v.end());

  vector<int64_t> require(n+2);

  int p=0;
  for (int i=1; i<=n; i++){
    // every friday adds 0.5
    int fridays=max(0, (i-v[i-1])*2);
    if (fridays>i){
      cout<<"buy a bigger fridge"<<endl;
      return 0;
    }
    require[i-fridays+1]++;
    require[i+1]--;
  }

  for (int i=0; i<=n; i++){
    require[i+1]+=require[i];
  }

  int64_t total=0;
  for (int i=1; i<=n; i++){
    total+=require[i];
    if (total>i*k){
      cout<<"impossible"<<endl;
      return 0;
    }
  }

  cout<<"possible"<<endl;
  return 0;
}
