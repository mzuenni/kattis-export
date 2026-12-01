#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

using ld = double;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k;
    cin >> n >> k;
    vector<vector<int>> g(n);
    for (int i=1; i<n; i++) {
        int p;
        cin >> p;
        g[p-1].push_back(i);
    }

    vector<vector<ld>> dp(n, vector<ld>(k+1, 1));
    auto dfs = [&](auto& self, int u) -> void {
        for (int v : g[u]) {
            self(self, v);
            auto old = dp[u];
            for (int i=0; i<=k; i++) {
                for (int j=0; i+j<=k; j++) {
                    for (int l=0; i+j+l<=k; l++) {
                        dp[u][i+j+l] = max(dp[u][i+j+l], old[i] + (l + 1) * dp[v][j]);
                    }
                }
            }
        }
    };
    dfs(dfs, 0);
    cout << setprecision(10) << dp[0][k] << '\n';
}
