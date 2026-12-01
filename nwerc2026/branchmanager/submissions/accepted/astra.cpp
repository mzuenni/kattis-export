#include <algorithm>
#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;
int main() {
  int n, k;
  cin >> n >> k;
  vector<vector<int>> ch(n);
  for (int i = 1, x; i < n; i++) {
    cin >> x;
    ch[x - 1].push_back(i);
  }
  vector<vector<double>> dp(n, vector<double>(k + 1));
  for (int u = n - 1; u >= 0; u--) {
    vector<double> a(k + 1, 1);
    for (int v : ch[u]) {
      vector<double> b(k + 1);
      for (int j = 0; j <= k; j++)
        for (int t = 0; t <= j; t++)
          b[j] = max(b[j], a[j - t] + dp[v][t]);
      a = b;
    }
    dp[u] = a;
    if (u)
      for (int j = 0; j <= k; j++)
        for (int t = 0; t <= j; t++)
          dp[u][j] = max(dp[u][j], (t + 1) * a[j - t]);
  }
  cout << setprecision(15) << dp[0][k];
}
