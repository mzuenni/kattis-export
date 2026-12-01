#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

// Bug: uses 32-bit float instead of double/long double; loses precision near w=1e9.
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
    vector<pair<int,int>> dp(states);

    // Otherwise, we binary search.
    float lo=0.f,hi=w;
    for (int i=60; i--;){
        // mid = Biggest allowed gap.
        float mid=(lo+hi)/2.f;

        // dp[have] = (number of groups of size >= mid, pending_group)
        fill(dp.begin(),dp.end(),make_pair(0,0));
        for (int have=0; have<states; have++){
            for (int i=0,j=1; i<n; i++,(j<<=1)) if (not (have&j)){
                int tot=dp[have].second+s[i];
                dp[have|j]=max(dp[have|j],{dp[have].first+(tot>=mid?1:0),(tot>=mid?0:tot)});
            }
        }

        if (dp[states-1].first>0 and dp[states-1].first*(d*2.f-mid) + (d*2.f-mid) + ss >= (float)w){
            lo=mid;
        }else{
            hi=mid;
        }
    }
    if (hi<1e-7f) hi=0.f;

    // Finally, say hi.
    cout.precision(8);
    cout<<hi/(d*2.f)<<endl;
}
