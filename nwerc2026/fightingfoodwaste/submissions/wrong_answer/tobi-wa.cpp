#include <algorithm>
#include <iostream>
#include <ranges>
#include <vector>
#define rep(i, a, b) for (ll i = (a); i < (b); i++)
using namespace std;
using ll = long long;
using vi = vector<ll>;
using pii = pair<ll, ll>;


int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    ll n, k; cin >> n >> k;
    vi a(n); for (ll &x : a) cin >> x;
    ranges::sort(a);
    vi capacity(2*n);
    capacity[0] = k;
    rep(i,0,n) {
        ll x = 2*max(i+1 - a[i], 0ll);
        if (i+1-x < 0)
            return cout << "impossible\n", 0;
        capacity[i+1-x]--, capacity[i+1]++;
    }
    ll c = 0, b = 0;
    rep(i,0,n) {
        c += capacity[i];
        if (c < 0) {
            b += c;
            c = 0;
        }
        if (b < 0) return cout << "impossible\n", 0;
        b += c;
    }
    cout << "possible\n";

    return 0;
}
