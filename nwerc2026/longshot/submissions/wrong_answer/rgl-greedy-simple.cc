#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

int main(){
  int64_t n,w,d; cin>>n>>w>>d;
  vector<int64_t> s(n); for (auto &i: s) cin>>i;
  sort(s.rbegin(),s.rend());

  int64_t ss=accumulate(s.begin(),s.end(),0ll);
  if (ss>=w){
    cout<<"1"<<endl;
    return 0;
  }

  long double lo=0.L,hi=w;
  for (int i=100; i--;){
    long double mid=(lo+hi)/2.L;

    int groups=0;
    int64_t tot=0;
    for (auto x: s){
      tot+=x;
      if (tot>=mid){
        groups++;
        tot=0;
      }
    }

    if (groups>0 and groups*(d*2L-mid) + (d*2L-mid) + ss >=w){
      lo=mid;
    }else{
      hi=mid;
    }
  }
  if (hi<1e-7L) hi=0L;

  cout.precision(8);
  cout<<hi/(d*2L)<<endl;
}
