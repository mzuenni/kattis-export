#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

// Bug: replaces bitmask DP with two-pointer greedy (largest + smallest until >= mid).
int main(){
    int64_t n,w,d; cin>>n>>w>>d;
    vector<int64_t> s(n); for (auto &i: s) cin>>i;
    sort(s.begin(),s.end());

    // More people than pitch = Easy mode.
    int64_t ss=accumulate(s.begin(),s.end(),0ll);
    if (ss>=w){
        cout<<"1"<<endl;
        return 0;
    }

    // Otherwise, we binary search.
    long double lo=0.L,hi=w;
    for (int i=100; i--;){
        long double mid=(lo+hi)/2.L;

        int groups=0;
        int l=0,r=(int)n-1;
        while (l<=r and s[r]>=mid){
            groups++;
            r--;
        }
        while (l<=r){
            int64_t tot=s[r--];
            while (l<=r and tot<mid){
                tot+=s[l++];
            }
            if (tot>=mid) groups++;
        }

        if (groups>0 and groups*(d*2L-mid) + (d*2L-mid) + ss >=w){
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
