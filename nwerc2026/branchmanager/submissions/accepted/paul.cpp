#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<int> p(n);
    for (int i = 1; i < n; i++) {
        cin >> p[i], p[i]--;
    }

    vector<int> sz(n, 1);
    for (int i = n-1; i > 0; i--) {
        sz[p[i]] += sz[i];
    }

    vector dp(n, vector<double>(k+1, 1));
    for (int i = n-1; i > 0; i--) {
        for (int a = 0; a <= k; a++) {
            for (int b = 0; b <= a; b++) {
                dp[p[i]][a] = max(dp[p[i]][a], sz[p[i]] - sz[i] + (b+1) * dp[i][a-b]);
            }
        }
    }

    cout << setprecision(15) << dp[0][k] << '\n';
}
