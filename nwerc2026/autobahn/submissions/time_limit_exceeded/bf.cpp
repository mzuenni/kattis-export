#include <iostream>
#include <array>
#include <vector>
#include <iomanip>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    vector<int> x(n),v(n);
    for(int i=0;i<n;++i) cin >> x[i] >> v[i];
    double ans=-1;
    for(int i=0;i<n;++i) {
        for(int j=i+1;j<n;++j) {
            int dx = x[j]-x[i];
            int dv = v[j]-v[i];
            if(dv!=0) {
                double inter = -double(dx)/dv;
                if(inter>=0) {
                    ans=max(ans,inter);
                }
            }
        }
    }
    if(ans==-1) cout << "no overtake\n";
    else cout << setprecision(16) << ans << '\n';

}