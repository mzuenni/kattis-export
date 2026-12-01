#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;
void cmax(auto& a, auto b) {a=max(a,b); }
int main() {
    int n,k; cin >> n >> k;
    vector<int> p(n);
    for(int i=1;i<n;++i) cin >> p[i],--p[i];
    vector dp(n,vector(k+1,0.f));
    vector<int> s(n,1);
    for(int ch=n-1;ch>0;--ch) {
        for(auto& x : dp[ch]) x+=s[ch];
        for(int i=0;i<=k;++i) for(int nw=0;i+nw<=k;++nw) {
            cmax(dp[p[ch]][i+nw],dp[ch][i]*(nw+1) - s[ch]);
        }
        s[p[ch]]+=s[ch];
    }
    cout << setprecision(10) << dp[0][k]+n << '\n';
}