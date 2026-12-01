#include <iostream>
#include <array>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    vector<array<int,2>> vx(n);
    for(auto& [v,x] : vx) {
        cin >> x >> v;
    }
    sort(begin(vx),end(vx));
    long double ans=-1;
    for(int i=0;i+1<n;++i) {
        int j= i+1;
        auto [vi,xi] = vx[i];
        auto [vj,xj] = vx[j];
        int dv = vj-vi;
        if(dv!=0) {
            long double inter = -(long double)(xj-xi)/dv;
            if(inter>=0) {
                ans=max(ans,inter);
            }
        }
    }
    if(ans==-1) cout << "no overtake\n";
    else cout << fixed << setprecision(16) << ans << '\n';
    
}