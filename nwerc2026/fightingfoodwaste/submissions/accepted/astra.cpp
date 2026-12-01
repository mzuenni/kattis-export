#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, k;
  cin >> n >> k;
  k = min(k, n);
  vector<long long> d(n), p(n), pre(n + 1);
  for (auto &v : d)
    cin >> v;
  sort(d.begin(), d.end());
  for (int i = 0; i < n; i++) {
    p[i] = max(0LL, 2 * (i + 1 - d[i]));
    if (p[i] > i + 1) {
      cout << "impossible\n";
      return 0;
    }
    pre[i + 1] = pre[i] + p[i];
  }
  priority_queue<long long, vector<long long>, greater<long long>> q;
  long long sum = 0;
  for (int i = n - 1; i >= 0; i--) {
    long long v = p[i] - i - 1;
    q.push(v);
    sum += v;
    if ((int)q.size() > k) {
      sum -= q.top();
      q.pop();
    }
    if ((int)q.size() == k && pre[i] + sum > 0) {
      cout << "impossible\n";
      return 0;
    }
  }
  cout << "possible\n";
}
