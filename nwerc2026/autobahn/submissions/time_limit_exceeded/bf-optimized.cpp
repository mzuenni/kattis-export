#pragma GCC optimize("Ofast")
#include <iterator>
#pragma GCC target("avx2")
#include <iostream>
#include <array>
#include <vector>
#include <iomanip>
using namespace std;
const int N = 1e6;
int x[N],v[N];
int sgn(int x) {
    return (x>0)-(x<0);
}
int main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    for(int i=0;i<n;++i) cin >> x[i] >> v[i];
    float ans=0;
    for(int i=0;i<n;++i) {
        for(int j=i+1;j<n;++j) {
            int dx = x[j]-x[i];
            int dv = v[j]-v[i];
            if(sgn(dx)+sgn(dv)==0) {
                float inter = -float(dx)/dv;
                ans=max(ans,inter);
            }
        }
    }
    cout << setprecision(9) << ans << '\n';

}