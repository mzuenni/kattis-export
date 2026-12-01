/*
Claude Code rewriting of bf-optimized to make it even more faster.
*/
#pragma GCC optimize("O3")
#include <bits/stdc++.h>
#pragma GCC target("avx2,fma")
using namespace std;
const int N = 1e6;
int x[N], v[N];
int main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    for(int i=0;i<n;++i) cin >> x[i] >> v[i];
    float ans = 0;
    const int B = 2048, K = 64;
    for(int jb=0;jb<n;jb+=B) {
        int je = min(n, jb+B);
        for(int i=0;i<je;++i) {
            int xi = x[i], vi = v[i];
            for(int j0=max(i+1,jb);j0<je;j0+=K) {
                int j1 = min(je, j0+K);
                int hit = 0;
                for(int j=j0;j<j1;++j) {
                    float dx = x[j]-xi, dv = v[j]-vi;
                    hit |= dv*(-dx-ans*dv) > 0;
                }
                if(hit) for(int j=j0;j<j1;++j) {
                    int dx = x[j]-xi, dv = v[j]-vi;
                    if((dx<0 && dv>0) || (dx>0 && dv<0)) ans = max(ans, -float(dx)/dv);
                }
            }
        }
    }
    cout << setprecision(9) << ans << '\n';
}
