#include <climits>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;
struct Edge {
  int u, v;
  ll w;
};
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, m;
  cin >> n >> m;
  vector<Edge> ed(m);
  vector<vector<pair<int, ll>>> g(n), rg(n);
  for (auto &e : ed) {
    cin >> e.u >> e.v >> e.w;
    --e.u;
    --e.v;
    g[e.u].push_back({e.v, e.w});
    rg[e.v].push_back({e.u, e.w});
  }
  auto dij = [&](const vector<vector<pair<int, ll>>> &adj) {
    vector<ll> d(n, LLONG_MAX / 4);
    vector<int> par(n, -1), h(n);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>>
        q;
    d[0] = 0;
    q.push({0, 0});
    while (!q.empty()) {
      auto [du, u] = q.top();
      q.pop();
      if (du != d[u])
        continue;
      for (auto [v, w] : adj[u]) {
        if (d[v] > du + w) {
          d[v] = du + w;
          h[v] = h[u] + 1;
          par[v] = u;
          q.push({d[v], v});
        } else if (d[v] == du + w && h[v] < h[u] + 1) {
          h[v] = h[u] + 1;
          par[v] = u;
        }
      }
    }
    return pair{d, par};
  };
  auto [df, pf] = dij(g);
  auto [dr, pr] = dij(rg);
  vector<vector<int>> rt(n), out(n), in(n);
  vector<int> children(n);
  for (int v = 1; v < n; v++) {
    children[pf[v]]++;
    rt[pr[v]].push_back(v);
  }
  for (auto e : ed)
    if (dr[e.u] + df[e.v] > e.w) {
      out[e.u].push_back(e.v);
      in[e.v].push_back(e.u);
    }
  vector<char> remain(n, 1);
  int vertices = n, edges = n - 1, branch = 0;
  ll crossing = 0;
  for (int c : children)
    branch += c > 1;
  auto toggle = [&](int u, bool add) {
    int p = pf[u];
    if (!add) {
      for (int v : out[u])
        if (remain[v])
          crossing++;
      for (int v : in[u])
        if (!remain[v])
          crossing--;
      branch -= children[u] > 1;
      edges -= children[u] + (p >= 0 && remain[p]);
      vertices--;
      if (p >= 0) {
        if (remain[p])
          branch -= children[p] > 1;
        --children[p];
        if (remain[p])
          branch += children[p] > 1;
      }
      remain[u] = 0;
    } else {
      for (int v : out[u])
        if (remain[v])
          crossing--;
      for (int v : in[u])
        if (!remain[v])
          crossing++;
      edges += children[u] + (p >= 0 && remain[p]);
      vertices++;
      if (p >= 0) {
        if (remain[p])
          branch -= children[p] > 1;
        ++children[p];
        if (remain[p])
          branch += children[p] > 1;
      }
      remain[u] = 1;
      branch += children[u] > 1;
    }
  };
  vector<int> ans;
  vector<pair<int, bool>> st{{0, false}};
  while (!st.empty()) {
    auto [u, exit] = st.back();
    st.pop_back();
    if (exit) {
      if (u)
        toggle(u, true);
      continue;
    }
    if (u)
      toggle(u, false);
    if (edges == vertices - 1 && branch == 0 && crossing == 0)
      ans.push_back(u + 1);
    st.push_back({u, true});
    for (int v : rt[u])
      st.push_back({v, false});
  }
  cout << ans.size() << '\n';
  for (int u : ans)
    cout << u << ' ';
  cout << '\n';
}
