#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>
#define rep(i, n) for (ll i = 0; i < (n); i++)
#define all(x) (x).begin(), (x).end()
using namespace std;
using ll = long long;
using vi = vector<ll>;
using pii = pair<ll, ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    ll n, w, d; cin >> n >> w >> d, d*=2;
    vi s(n); rep(i,n) cin >> s[i];
    w -= reduce(all(s));
    double lo = 0, hi = d;
    while (hi - lo > d*1e-7) {
        double mid = (lo+hi)/2;
        vector<pii> dp(1<<n);
        rep(mask,1<<n) rep(i,n) {
            if (mask >> i & 1) continue;
            auto [x, y] = dp[mask];
            dp[mask | 1 << i] = max(
                dp[mask | 1 << i],
                y + s[i] <= d-mid ? pii(x, y+s[i]) : pii(x+1, 0)
            );
        }
        if (dp.back().first+1 >= w/mid) hi = mid;
        else lo = mid;
    }
    cout << setprecision(9) << fixed << 1-lo/d << endl;

    return 0;
}