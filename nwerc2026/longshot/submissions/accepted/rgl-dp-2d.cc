#include <algorithm>
#include <cstdint>
#include <iostream>
#include <cmath>
#include <map>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

int main(){
    int64_t n,w,d; cin>>n>>w>>d;
    vector<int64_t> s(n); for (auto &i: s) cin>>i;

    int64_t ss=accumulate(s.begin(),s.end(),0ll);
    if (ss>=w){
        cout<<"1"<<endl;
        return 0;
    }

    int const states=(1<<n);
    static int64_t dp[1<<18][19];

    // memoize results from the binary search, because the inner
    // dp only uses the integer part.
    map<int64_t,int> solutions;

    long double lo=0.L,hi=w;
    for (int iter=100; iter--;){
      // mid = Biggest allowed gap.
      long double mid=(lo+hi)/2.L;

      int64_t need=(int64_t)ceil(mid)+0.5L;
      int best=0;
      if (not solutions.count(need)){
        // dp[avail][groups] = size_pending_group
        for (int i=(1<<n); i--;) for (int j=n+1; j--;) dp[i][j]=-1;
        for (int i=(1<<n); i--;) dp[i][0]=0;

        for (int avail=(1<<n); avail--;){
          for (int made=0; made<n and dp[avail][made]!=-1; made++){
            if (dp[avail][made]>=need and dp[avail][made+1]==-1){
              dp[avail][made+1]=0;
            }
            for (int i=n; i--;){
              if ((avail&(1<<i))){
                int64_t to=dp[avail][made]+s[i];
                dp[avail&~(1<<i)][made]=max(dp[avail&~(1<<i)][made],to);
              }
            }
          }
        }
        for (int i=0; i<=n; i++)
          if (dp[0][i]!=-1)
            best=i;
        solutions[need]=best;
      }else{
        best=solutions[need];
      }

      if (best>0 and best*(d*2L-mid) + (d*2L-mid) + ss >=w){
        lo=mid;
      }else{
        hi=mid;
      }
    }
    if (hi<1e-7L) hi=0L;

    cout.precision(9);
    cout<<hi/(d*2L)<<endl;
}
