#include <algorithm>
#include <climits>
#include <iostream>
#include <iterator>
#include <queue>
#include <random>
#include <ranges>
#include <utility>
#include <vector>

#define rep(i, a, b) for (ll i = (a); i < (b); i++)
#define sz(x) (ll)(x.size())
using namespace std;
using ll = long long;
using vi = vector<ll>;
using vvi = vector<vi>;
using pii = pair<ll, ll>;

mt19937_64 rng(0);

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    ll n, m; cin >> n >> m;
    vector<vector<pii>> g(n), gt(n); rep(i,0,m) {
        ll u, v, w; cin >> u >> v >> w;
        --u, --v;
        g[u].emplace_back(v, w);
        gt[v].emplace_back(u, w);
    }

    auto dijkstra = [&](auto &adj, ll s) {
        priority_queue<pair<pii, ll>> pq;
        vector<pii> dist(n, {-1e18, 0});
        vi p(n, -1);
        pq.emplace(dist[s] = pii(0, 0), s);
        while (sz(pq)) {
            auto [d, u] = pq.top(); pq.pop();
            if (dist[u] != d) continue;
            for (auto [v, w] : adj[u]) {
                pii r{d.first - w, d.second+1};
                if (dist[v] < r) pq.emplace(dist[v] = r, v), p[v] = u;
            }
        }
        auto d = dist | views::keys;
        return pair(vi(d.begin(), d.end()), p);
    };

    auto [d, p] = dijkstra(g, 0);
    auto [dr, pr] = dijkstra(gt, 0);

    // a bit of an artificial mistake, but something like this could happen
    rep(u, 0, n) {
        ll best = LLONG_MAX;
        pii e;
        for (auto [v,w] : g[u]) {
            ll saving = -dr[u] - d[v] - w;
            if (saving > 0 && saving < best) best = saving, e = {v,w};
        }
        if (best == LLONG_MAX) g[u].clear();
        else g[u] = {e};
    }

    ll U = 0;
    vi hash(n); rep(i,0,n) U ^= (hash[i] = rng());

    vi q; rep(i,0,n) if (p[i] != -1) q.emplace_back(i);
    ranges::sort(q, {}, [&](ll i) { return -d[i]; });

    vi path(n);
    for (ll i : q) path[i] = hash[i] ^ path[p[i]];
    ranges::sort(path);

    vvi tree(n);
    rep(u,1,n) if (pr[u] != -1) tree[pr[u]].emplace_back(u);

    vi need(n), seen(n), ans;
    ll cnt = 0;
    auto f = [&](auto&& dfs, ll u, ll h) -> void {
        h ^= hash[u];
        seen[u] = true;
        ll r = exchange(need[u], 0);
        cnt -= r;
        for (auto [v, w] : g[u])
            if (-dr[u] + -d[v] > w && !seen[v]) ++need[v], ++cnt;
        if (!cnt && ranges::binary_search(path, h ^ U)) ans.emplace_back(u);
        for (ll v : tree[u]) dfs(dfs, v, h);
        for (auto [v, w] : g[u])
            if (-dr[u] + -d[v] > w && !seen[v]) --need[v], --cnt;
        cnt += r;
        need[u] = r;
        seen[u] = false;
    }; f(f, 0,0);
    cout << sz(ans) << "\n";
    rep(i,0,sz(ans)) cout << ans[i]+1 << " \n"[i == sz(ans)-1];
    if (empty(ans)) cout << "\n";

    return 0;
}
