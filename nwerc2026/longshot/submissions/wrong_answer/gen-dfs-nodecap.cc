// Node-capped Branch-and-Bound DFS heuristic (3.1M/check, 84M total cap).
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using ll = long long;

constexpr ll kMaxCheckNodes = 3'100'000, kMaxTotalNodes = 84'000'000;

bool dfs(int idx, int done, ll cur, int kt, ll T, ll need,
         const vector<ll>& s, vector<uint8_t>& used, ll& nodes, ll& tot_nodes) {
    if (done >= kt) return true;
    if (++nodes > kMaxCheckNodes || ++tot_nodes > kMaxTotalNodes) return false;
    if (done + (cur + need) / T < kt) return false;

    ll last_skip = -1;
    int n = int(s.size());
    for (int i = idx; i < n; ++i) {
        if (used[i] || s[i] == last_skip) continue;
        if (cur + s[i] < T && cur + need < T) continue;
        used[i] = 1;
        bool ok = (cur + s[i] >= T)
            ? dfs(0, done + 1, 0, kt, T, need - s[i], s, used, nodes, tot_nodes)
            : dfs(i + 1, done, cur + s[i], kt, T, need - s[i], s, used, nodes, tot_nodes);
        used[i] = 0;
        if (ok) return true;
        if (nodes > kMaxCheckNodes || tot_nodes > kMaxTotalNodes) return false;
        last_skip = s[i];
        if (cur == 0) break;
    }
    return false;
}

bool check(double p, int n, ll w, ll L, ll tot, const vector<ll>& s, ll& tot_nodes) {
    if (p <= 0.0) return true;
    double M = p * double(L), denom = double(L) - M;
    if (denom <= 0.0) return false;
    double req = double(w - tot) / denom;
    if (req > n + 1.5) return false;
    ll k_min = max<ll>(1, ll(ceil(req - 1.0 - 1e-11)));
    ll T = ll(ceil(M - 1e-11));
    if (T <= 0) return true;
    if (k_min > n || tot < k_min * T) return false;
    vector<uint8_t> used(n, 0);
    ll nodes = 0;
    return dfs(0, 0, 0, int(k_min), T, tot, s, used, nodes, tot_nodes);
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; ll w, d; if (!(cin >> n >> w >> d)) return 0;
    vector<ll> s(n); for (ll& x : s) cin >> x;
    sort(s.rbegin(), s.rend());
    ll tot = accumulate(s.begin(), s.end(), 0LL), L = 2 * d;
    if (tot >= w) { cout << "1\n"; return 0; }
    if (ll(n + 1) * L + tot <= w) { cout << "0\n"; return 0; }

    double lo = 0.0, hi = 1.0;
    ll tot_nodes = 0;
    for (int it = 0; it < 70; ++it) {
        double mid = 0.5 * (lo + hi);
        (check(mid, n, w, L, tot, s, tot_nodes) ? lo : hi) = mid;
    }
    cout << fixed << setprecision(15) << lo << '\n';
}
