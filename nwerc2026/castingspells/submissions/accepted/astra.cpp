#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n, s;
  cin >> n >> s;
  unordered_map<string, int> id;
  string str;
  for (int i = 0; i < s; i++) {
    cin >> str;
    id[str] = s - 1 - i;
  }
  int N = 1 << s;
  vector<int> a(n);
  vector<double> f(N), win(N);
  for (int &x : a) {
    int t;
    cin >> t;
    while (t--) {
      cin >> str;
      x |= 1 << id[str];
    }
    f[x]++;
  }
  for (int b = s - 1; b >= 0; b--) {
    int len = 1 << b;
    for (int start = 0; start < N; start += 2 * len) {
      double sum = 0;
      for (int j = 0; j < len; j++)
        sum += f[start + len + j];
      for (int j = 0; j < len; j++) {
        win[start + j] += .5 * sum;
        double x = f[start + j], y = f[start + len + j];
        f[start + j] = x + .5 * y;
        f[start + len + j] = y + .5 * x;
      }
    }
  }
  int l = s / 2, h = s - l, L = 1 << l, H = 1 << h;
  vector<double> weight(max(L, H));
  for (int i = 0; i < (int)weight.size(); i++)
    weight[i] = ldexp(1., -__builtin_popcount((unsigned)i));
  vector<double> tab(N);
  cout << fixed << setprecision(10);
  for (int x : a) {
    int hi = x >> l, lo = x & (L - 1);
    double ans = 1 + win[x];
    const double *row = &tab[hi * L];
    for (int j = 0; j < L; j++)
      ans += row[j] * weight[j ^ lo];
    cout << ans << '\n';
    for (int j = 0; j < H; j++)
      tab[j * L + lo] += weight[j ^ hi];
  }
}
