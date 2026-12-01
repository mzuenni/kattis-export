#include <algorithm>
#include <iostream>
#include <iterator>
#include <queue>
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

    vi q; rep(i,0,n) if (p[i] != -1) q.emplace_back(i);
    ranges::sort(q, {}, [&](ll i) { return -d[i]; });

    vector<pii> path(n);
    for (ll i : q) {
        path[i] = path[p[i]];
        ++path[i].first;
        path[i].second += i + 1;
    }
    ranges::sort(path);

    vvi tree(n);
    rep(u,1,n) if (pr[u] != -1) tree[pr[u]].emplace_back(u);

    vi need(n), seen(n), ans;
    ll cnt = 0;
    auto f = [&](auto&& dfs, ll u, ll count, ll sum) -> void {
        ++count;
        sum += u + 1;
        seen[u] = true;
        ll r = exchange(need[u], 0);
        cnt -= r;
        for (auto [v, w] : g[u])
            if (-dr[u] + -d[v] > w && !seen[v]) ++need[v], ++cnt;
        pii remaining{n - count, n * (n + 1) / 2 - sum};
        if (!cnt && ranges::binary_search(path, remaining)) ans.emplace_back(u);
        for (ll v : tree[u]) dfs(dfs, v, count, sum);
        for (auto [v, w] : g[u])
            if (-dr[u] + -d[v] > w && !seen[v]) --need[v], --cnt;
        cnt += r;
        need[u] = r;
        seen[u] = false;
    }; f(f, 0, 0, 0);
    cout << sz(ans) << "\n";
    rep(i,0,sz(ans)) cout << ans[i]+1 << " \n"[i == sz(ans)-1];
    if (empty(ans)) cout << "\n";

    return 0;
}
