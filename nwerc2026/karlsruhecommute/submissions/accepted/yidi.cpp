#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> g(n);
    for (int ii=0; ii<m; ii++) {
        int l;
        cin >> l;
        vector<int> a(l);
        for (int& e : a) cin >> e, e--;
        for (int i=l-2; i>0; i--) a.push_back(a[i]);
        for (int i=0; i<k; i++) a.push_back(a[i]);
        for (int i=0; i<2*l-2; i++) {
            g[a[i]].push_back(a[i+k]);
        }
    }

    vector<bool> vis(n);
    auto dfs = [&](auto& self, int u) -> void {
        vis[u] = true;
        for (int v : g[u]) if (!vis[v]) self(self, v);
    };
    dfs(dfs, 0);
    cout << (vis[n-1] ? "" : "im") << "possible\n";
}
