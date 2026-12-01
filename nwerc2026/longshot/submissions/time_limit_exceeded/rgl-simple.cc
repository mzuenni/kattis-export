#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

int main(){
    int64_t n,w,d; cin>>n>>w>>d;
    vector<int64_t> s(n); for (auto &i: s) cin>>i;

    // More people than pitch = Easy mode.
    int64_t ss=accumulate(s.begin(),s.end(),0LL);
    if (ss>=w){
        cout<<"1"<<endl;
        return 0;
    }

    // Calculate sizes of all subsets.
    int const states=(1<<n);
    vector<int64_t> width(states);
    for (int i=n; i--;) width[1<<i]=s[i];
    for (int i=1; i+1<states; i++) width[i+1]=width[(i+1)&i]+width[(i+1)&~i];

    // Otherwise, we binary search.
    long double lo=0.L,hi=w;
    for (int i=100; i--;){
        // mid = Biggest allowed gap.
        long double mid=(lo+hi)/2.L;

        // dp[have] = number of groups of size >= mid.
        vector<int> dp(states);
        for (int have=0; have<states; have++){
            for (int had=(have-1)&have; had!=have; had=(had-1)&have){
                dp[have]=max(dp[have],dp[had]+(width[have&~had]>=mid));
            }
        }

        if (dp[states-1]>0 and dp[states-1]*(d*2L-mid) + (d*2L-mid) + ss >=w){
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
