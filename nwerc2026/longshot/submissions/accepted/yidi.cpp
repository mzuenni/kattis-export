#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;
using ld = long double;
#define all(x) ::begin(x), ::end(x)

int main() {
    int n;
    ll w, d;
    cin >> n >> w >> d;
    d = 2*d;

    vector<ll> s(n);
    for (ll& e : s) cin >> e;
    ll sm = accumulate(all(s), 0LL);

    ld l = 0, r = d;
    for (int it=0; it<100; it++) {
        ld m = (l+r) / 2;

        vector<pair<int, ll>> dp(1<<n);
        for (int msk=0; msk<(1<<n); msk++) {
            auto [cnt, x] = dp[msk];
            for (int i=0; i<n; i++) if (!(msk>>i & 1)) {
                if (x + s[i] >= m) {
                    dp[msk | (1<<i)] = max(dp[msk | (1<<i)], {cnt + 1, 0});
                } else {
                    dp[msk | (1<<i)] = max(dp[msk | (1<<i)], {cnt, x + s[i]});
                }
            }
        }
        ll x = dp.back().first;

        ld covered = 0;
        if (x > 0) {
            covered = x * d + (d - m); // (x+1) * (d-m) + sm
            covered += sm - (x * m);
        }
        if (covered >= w) l = m;
        else r = m;
    }
    ld ans = l / d;
    cout << setprecision(12) << ans << endl;
}
