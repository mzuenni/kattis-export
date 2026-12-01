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
            for (int a = 0; a <= k; a++) {
                for (int b = 0; a+b <= k; b++) {
                    for (int c = 0; a+b+c <= k; c++) {
                        double cur = dp[u][a] + (b+1) * dp[v][c] - sz[v];
                        dp[u][a+b+c] = max(dp[u][a+b+c], cur);
                    }
                }
            }
        }
    };

    rec(rec, 0);

    cout << setprecision(20) << dp[0][k] << '\n';
}
