#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

// Correct algorithm, but uses std::map<int, pair<int, int>> for the bitmask DP:
// O(100 * n^2 * 2^n) tree lookups/insertions.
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

    // Otherwise, we binary search.
    long double lo=0.L,hi=w;
    for (int i=100; i--;){
        // mid = Biggest allowed gap.
        long double mid=(lo+hi)/2.L;

        // dp[have] = (number of groups of size >= mid, pending_group)
        map<int,pair<int,int>> dp;
        dp[0]={0,0};
        for (int have=0; have<states; have++){
            auto cur=dp[have];
            for (int i=0,j=1; i<n; i++,(j<<=1)) if (not (have&j)){
                int tot=cur.second+s[i];
                pair<int,int> cand={cur.first+(tot>=mid?1:0),(tot>=mid?0:tot)};
                auto &nxt=dp[have|j];
                if (cand>nxt) nxt=cand;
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
