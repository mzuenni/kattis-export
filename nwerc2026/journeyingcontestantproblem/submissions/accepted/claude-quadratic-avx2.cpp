// Cheese: same trees + coverage hash as tobi.cpp, but the shortcut check is done
// by brute force: for every candidate s that passes the coverage hash, scan ALL
// "bad" edges (u,v) (w < dr(u) + d(v)) and reject s if u is an ancestor of s in
// the reverse shortest-path tree while v is not.
// Worst case O(n * m), but the scan is branchless/vectorized and exits early.
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2")
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <queue>
#include <random>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;

static char buf[1 << 25];
int bufpos = 0, buflen = 0;
inline int gc() {
    if (bufpos == buflen) { buflen = fread(buf, 1, sizeof buf, stdin); bufpos = 0; if (buflen <= 0) return -1; }
    return buf[bufpos++];
}
inline ll readInt() {
    int c = gc();
    while (c < '0') c = gc();
    ll x = 0;
    while (c >= '0') x = x * 10 + (c - '0'), c = gc();
    return x;
}

int main() {
    int n = readInt(), m = readInt();
    vector<vector<pair<int, ll>>> g(n), gt(n);
    for (int i = 0; i < m; i++) {
        int u = readInt() - 1, v = readInt() - 1;
        ll w = readInt();
        g[u].emplace_back(v, w);
        gt[v].emplace_back(u, w);
    }

    // Dijkstra from 0, ties broken by maximum number of edges.
    auto dijkstra = [&](auto& adj) {
        using P = pair<ll, ll>;
        priority_queue<pair<P, int>> pq;
        vector<P> dist(n, {-(ll)4e18, 0});
        vector<int> p(n, -1);
        pq.push({dist[0] = {0, 0}, 0});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (dist[u] != d) continue;
            for (auto [v, w] : adj[u]) {
                P r{d.first - w, d.second + 1};
                if (dist[v] < r) pq.push({dist[v] = r, v}), p[v] = u;
            }
        }
        vector<ll> res(n);
        for (int i = 0; i < n; i++) res[i] = -dist[i].first;
        return pair(res, p);
    };
    auto [d, p] = dijkstra(g);
    auto [dr, pr] = dijkstra(gt);

    mt19937_64 rng(1234);
    vector<uint64_t> hsh(n);
    uint64_t U = 0;
    for (auto& x : hsh) U ^= (x = rng());

    // hashes of all forward tree paths x -> t (excluding x itself via U trick)
    vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int a, int b) { return d[a] < d[b]; });
    vector<uint64_t> fpath(n);
    for (int i : ord) fpath[i] = p[i] >= 0 ? hsh[i] ^ fpath[p[i]] : 0;
    sort(fpath.begin(), fpath.end());

    // reverse tree: Euler tour + prefix hashes
    vector<vector<int>> tree(n);
    for (int u = 1; u < n; u++) tree[pr[u]].push_back(u);
    vector<int> tin(n), tout(n);
    vector<uint64_t> rh(n);
    {
        vector<pair<int, int>> st{{0, 0}};
        rh[0] = hsh[0];
        int T = 0;
        tin[0] = T++;
        while (!st.empty()) {
            auto& [u, i] = st.back();
            if (i < (int)tree[u].size()) {
                int v = tree[u][i++];
                rh[v] = rh[u] ^ hsh[v];
                tin[v] = T++;
                st.push_back({v, 0});
            } else {
                tout[u] = T - 1;
                st.pop_back();
            }
        }
    }

    // bad edges: would be a shortcut if u is on the s->x part and v on the x->t part
    vector<int> au, bu, av, bv;  // tin/tout of u and v
    for (int u = 0; u < n; u++)
        for (auto [v, w] : g[u])
            // skip edges whose head is an ancestor of the tail: harmless for every s
            if (dr[u] + d[v] > w && !(tin[v] <= tin[u] && tin[u] <= tout[v])) au.push_back(tin[u]), bu.push_back(tout[u]), av.push_back(tin[v]), bv.push_back(tout[v]);
    int B = au.size();
    const int BLK = 256;
    int Bp = (B + BLK - 1) / BLK * BLK;
    // padding: u's interval empty -> never an ancestor
    au.resize(Bp, 1); bu.resize(Bp, 0); av.resize(Bp, 0); bv.resize(Bp, 0);

    vector<int> ans;
    int last = -1;
    auto violated = [&](int e, int t) {
        return au[e] <= t && t <= bu[e] && !(av[e] <= t && t <= bv[e]);
    };
    for (int s = 0; s < n; s++) {
        if (!binary_search(fpath.begin(), fpath.end(), rh[s] ^ U)) continue;
        int t = tin[s];
        if (last >= 0 && violated(last, t)) continue;
        bool ok = true;
        for (int b = 0; b < Bp && ok; b += BLK) {
            int any = 0;
            for (int e = b; e < b + BLK; e++)
                any |= (au[e] <= t) & (t <= bu[e]) & ((av[e] > t) | (t > bv[e]));
            if (any) {
                ok = false;
                for (int e = b; e < b + BLK; e++)
                    if (violated(e, t)) { last = e; break; }
            }
        }
        if (ok) ans.push_back(s);
    }

    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) printf("%d%c", ans[i] + 1, i + 1 == ans.size() ? '\n' : ' ');
    if (ans.empty()) printf("\n");
}
