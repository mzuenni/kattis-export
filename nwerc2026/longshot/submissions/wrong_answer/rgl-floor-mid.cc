#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

// Bug: truncates mid to integer threshold (floor instead of ceil) in the DP.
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
    long double lo=0.L,hi=w;
    for (int i=100; i--;){
        // mid = Biggest allowed gap.
        long double mid=(lo+hi)/2.L;
        int64_t need=mid; // oh no: skills are integers, right? :(

        // dp[have] = (number of groups of size >= need, pending_group)
        fill(dp.begin(),dp.end(),make_pair(0,0));
        for (int have=0; have<states; have++){
            for (int i=0,j=1; i<n; i++,(j<<=1)) if (not (have&j)){
                int tot=dp[have].second+s[i];
                dp[have|j]=max(dp[have|j],{dp[have].first+(tot>=need?1:0),(tot>=need?0:tot)});
            }
        }

        if (dp[states-1].first>0 and dp[states-1].first*(d*2L-mid) + (d*2L-mid) + ss >=w){
            lo=mid;
        }else{
            hi=mid;
        }
    }
    if (hi<1e-7L) hi=0L;

    // Finally, say hi.
    cout.precision(8);
    cout<<hi/(d*2L)<<endl;
}
