#include<bits/stdc++.h>
#pragma GCC optimize("O3")
#pragma GCC target("avx2,avx")
#define rep(i, n) for (int i = 0; i < (n); i++)
using namespace std;
using ll = long long;
using u32 = uint32_t;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    ll n, s; cin >> n >> s;
    map<string, ll> spells;
    rep(i,s) {
        string t; cin >> t;
        spells[t] = s-i-1;
    }
    vector<u32> nums(n);
    rep(i,n) {
        ll k; cin >> k;
        rep(j,k) {
            string t; cin >> t;
            nums[i] |= 1u << spells[t];
        }
    }

    constexpr ll k = 9;
    array<array<ll, 1<<k>, 1<<k> wins{};
    rep(a,1<<k) rep(b,1<<k) for (int i = k-1, c = 0; i >= 0; --i) {
        u32 x = (a >> i) & 1, y = (b >> i) & 1;
        if (x > y) wins[a][b] += 1 << (i + c);
        c += x == y;
    }

    vector<ll> ans(n);
    array<array<array<int, k+1>, 1<<k>, 1<<k> dp{};
    array<ll, 1<<k> upper{};
    constexpr u32 m = (1 << k) - 1;
    rep(i,n) {
        u32 lo = nums[i] & m, hi = nums[i] >> k;
        rep(b,1<<k) ans[i] += 1ll * upper[b] * (wins[hi][b] << k);
        rep(b,1<<k) rep(c,k+1) ans[i] += 1ll * dp[hi][b][c] * (wins[lo][b] << c);
        rep(b,1<<k) dp[b][lo][popcount(hi ^ m ^ b)]++;
        upper[hi]++;
    }
    dp = {}, upper = {};
    for (int i = n-1; i >= 0; --i) {
        u32 lo = nums[i] & m, hi = nums[i] >> k;
        rep(b,1<<k) ans[i] += upper[b] * (wins[hi][b] << k);
        rep(b,1<<k) {
            ll cb = 1 << popcount(lo ^ m ^ b);
            rep(c,k+1) ans[i] += 1ll * dp[hi][b][c] * ((wins[lo][b] + cb) << c);
        }
        rep(b,1<<k) dp[b][lo][popcount(hi ^ m ^ b)]++;
        upper[hi]++;
    }
    cout << setprecision(9) << fixed;
    rep(i,n) cout << n - ans[i] / (double)(1 << 2*k) << " \n"[i == n-1];
    return 0;
}