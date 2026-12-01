#include<bits/stdc++.h>
#define rep(i, a, b) for (ll i = (a); i < (b); i++)
#define all(x) (x).begin(), (x).end()
#define sz(x) (ll)size(x)
using namespace std;
using ll = long long;
using pii = pair<ll, ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    ll n; cin >> n;
    vector<pii> cars(n);
    for (auto& [v, x] : cars)
        cin >> x >> v;
    ranges::sort(cars);
    double lo = 0, hi = 1e9+10;
    while (hi - lo > 1e-7 * max(1.0, abs((lo + hi) / 2.0))) {
        double mid = (lo + hi) / 2;
        if (ranges::is_sorted(cars | views::transform([&](pii vx) {
            auto [v, x] = vx;
            return v * mid + x;
        })))
            hi = mid;
        else
            lo = mid;
    }
    cout << setprecision(9) << fixed << lo << endl;

    return 0;
}