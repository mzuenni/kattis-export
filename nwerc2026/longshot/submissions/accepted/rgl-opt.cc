#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

int main(){
    int64_t n,w,d; cin>>n>>w>>d;
    vector<int64_t> s(n); for (auto &i: s) cin>>i;

    // More people than pitch = Easy mode.
    int64_t ss=accumulate(s.begin(),s.end(),0ll);
    if (ss>=w){
        cout<<"1"<<endl;
        return 0;
    }

    int const states=(1<<n);
    vector<pair<int,int64_t>> dp(states);

    // Otherwise, we binary search.
    long double lo=0.L,hi=w;

    // memoize results from the binary search, because the inner
    // dp only uses the integer part.
    map<int64_t,int> solutions;

    for (int iter=200; iter--;){
        // mid = Biggest allowed gap.
        long double mid=(lo+hi)/2.L;

        int64_t need=(int64_t)ceil(mid)+0.5L;
        if (not solutions.count(need)){
          // dp[have] = (number of groups of size >= mid, pending_group)
          fill(dp.begin(),dp.end(),make_pair(0,int64_t{0}));
          for (int have=0; have<states; have++){
            for (int i=0,j=1; i<n; i++,(j<<=1)) if (not (have&j)){
              int64_t tot=dp[have].second+s[i];
              dp[have|j]=max(dp[have|j],{dp[have].first+(tot>=mid?1:0),(tot>=mid?int64_t{0}:tot)});
            }
          }
          solutions[need]=dp[states-1].first;
        }
        int64_t dpr=solutions[need];

        if (dpr>0 and dpr*(d*2L-mid) + (d*2L-mid) + ss >=w){
            lo=mid;
        }else{
            hi=mid;
        }
    }
    if (hi<1e-10L) hi=0L;

    cout.precision(12);
    cout<<hi/(d*2L)<<endl;
}
