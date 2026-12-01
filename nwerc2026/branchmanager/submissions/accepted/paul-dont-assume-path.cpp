#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) {
        int p; cin >> p;
        adj[p-1].push_back(i);
    }

    vector<int> sz(n, 1);
    vector<vector<double>> dp(n);

    auto rec = [&](const auto &self, int u) -> void {
        for (int v: adj[u]) {
            self(self, v);
            sz[u] += sz[v];
        }
        dp[u].assign(k+1, sz[u]);
        for (int v: adj[u]) {
            vector<double> cur(k+1);
            for (int a = 0; a <= k; a++) {
                for (int b = 0; a+b <= k; b++) {
                    cur[a+b] = max(cur[a+b], (a+1) * dp[v][b] - sz[v]);
                }
            }
            for (int a = 0; a <= k; a++) {
                for (int b = 0; a+b <= k; b++) {
                    dp[u][a+b] = max(dp[u][a+b], dp[u][a] + cur[b]);
                }
            }
        }
    };

    rec(rec, 0);

    cout << setprecision(20) << dp[0][k] << '\n';
}
