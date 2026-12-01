#include <algorithm>
#include <ext/pb_ds/priority_queue.hpp>
#include <functional>
#include <iostream>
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

struct Edge { ll u, v, w; };

struct DSU {
    vi p, h;
    DSU(ll n): p(n, -1), h(n) {}
    pii find(ll u) {
        if (p[u] < 0) return {u, h[u]};
        auto [r, x] = find(p[u]);
        x ^= h[u];
        p[u] = r;
        h[u] = x ^ h[r];
        return {r, x};
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    ll n, m; cin >> n >> m;
    ll U = 0;
    vi hash(n); rep(i,0,n) U ^= (hash[i] = rng());
    auto hashes = hash;
    ranges::sort(hashes);

    DSU dsu(n);
    using Heap = __gnu_pbds::priority_queue<pii, greater<pii>>;
    vector<Heap> pq(n);
    vvi g(n);
    vi p(n, -1);
    vector<Edge> edges(m); rep(i,0,m) {
        auto &[u, v, w] = edges[i]; cin >> u >> v >> w;
        --u, --v;
        pq[v].push({w, i});
    }

    ll cur = 0;
    for (;;) {
        if (p[cur] != -1) {
            ll v = dsu.find(p[cur]).first;
            while (v != cur) {
                ll prev = dsu.find(p[v]).first;
                if (dsu.p[cur] > dsu.p[v]) swap(cur, v);
                dsu.p[cur] += dsu.p[v];
                dsu.h[v] ^= dsu.h[cur];
                dsu.p[v] = cur;
                pq[cur].join(pq[v]);
                v = dsu.find(prev).first;
            }
        }
        auto &q = pq[cur];
        while (sz(q) && dsu.find(edges[q.top().second].u).first == cur) q.pop();
        if (empty(q)) break;
        ll id = q.top().second; q.pop();
        auto [u, v, w] = edges[id];
        ll h = hash[u] ^ dsu.find(v).second;
        p[cur] = u;
        g[u].emplace_back(id);
        U ^= h;
        dsu.h[cur] ^= h;
        cur = dsu.find(u).first;
    }

    vi seen(n);
    ll trials = 0;
    rep(s,0,n) {
        if (trials == 2) break;
        ll h = U ^ dsu.find(s).second;
        if (!ranges::binary_search(hashes, h)) continue;
        ++trials;
        vi path, change(n), d(n, -1);
        ll u = s;
        d[u] = 0;
        for (;;) {
            path.emplace_back(u);
            ll next = -1;
            for (ll id : g[u]) if (d[edges[id].v] == -1) { next = id; break; }
            if (next == -1) break;
            auto [a, v, w] = edges[next];
            d[v] = d[u] + w;
            u = v;
        }
        if (sz(path) != n || hash[u] != h) continue;
        ll len = 1LL << 60;
        for (auto [a, b, w] : edges) if (a == u && b == s) len = d[u] + w;
        ll cnt = 0;
        for (auto [u, v, w] : edges) {
            ll dist = d[v] - d[u];
            if (dist < 0) dist += len;
            if (w >= dist) continue;
            ++change[v], --change[u];
            cnt += d[u] < d[v];
        }
        for (ll v : path) {
            if (!cnt) seen[v] = true;
            cnt += change[v];
        }
    }
    vi ans; rep(u,0,n) if (seen[u]) ans.emplace_back(u);
    cout << sz(ans) << "\n";
    rep(i,0,sz(ans)) cout << ans[i]+1 << " \n"[i == sz(ans)-1];
    if (empty(ans)) cout << "\n";

    return 0;
}
