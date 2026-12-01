#include <algorithm>
#include <ext/pb_ds/priority_queue.hpp>
#include <functional>
#include <iostream>
#include <utility>
#include <vector>

#define rep(i, a, b) for (int i = (a); i < (b); i++)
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
    vector<vector<pii>> g(n);
    rep(i,0,m) {
        ll u, v, w; cin >> u >> v >> w;
        --u, --v;
        g[u].emplace_back(v, w);
    }
    rep(u,0,n)
        ranges::sort(g[u], {}, [&](pii &a) { return a.second; });

    vi ans;
    vi visited(n, -1), dist(n, 1e18);
    using pq = __gnu_pbds::priority_queue<pii, greater<>>;
    pq q;
    vector<pq::point_iterator> it(n);
    rep(s,0,n) {
        vi modified{s};
        it[s] = q.push({dist[s] = 0, s});
        ll u = s, len = 0, d = 0;
        for (;;) {
            if (q.top() != pii(d, u)) break;
            q.pop();
            ++len;
            visited[u] = s;
            ll nx = -1;
            for (auto [v, w] : g[u]) {
                if (visited[v] == s) continue;
                if (nx == -1) nx = v, d += w;
                if (dist[u]+w < dist[v]) {
                    dist[v] = dist[u]+w;
                    modified.emplace_back(v);
                    if (it[v] == nullptr) it[v] = q.push({dist[v], v});
                    else q.modify(it[v], {dist[v], v});
                }
            }
            if (nx == -1) break;
            u = nx;
        }
        if (len == n) ans.push_back(s);
        for (ll v : modified) dist[v] = 1e18, it[v] = nullptr;
        q.clear();
    }

    cout << sz(ans) << "\n";
    rep(i,0,sz(ans)) cout << ans[i]+1 << " \n"[i == n-1];

    return 0;
}