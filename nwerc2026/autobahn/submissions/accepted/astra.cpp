#include <algorithm>
#include <iomanip>
#include <iostream>
#include <map>
#include <utility>
using namespace std;
int main() {
  int n;
  cin >> n;
  map<long long, pair<long long, long long>> m;
  while (n--) {
    long long x, v;
    cin >> x >> v;
    if (!m.count(v))
      m[v] = {x, x};
    else {
      m[v].first = min(m[v].first, x);
      m[v].second = max(m[v].second, x);
    }
  }
  long double lo = 0, hi = 1e9;
  for (int z = 0; z < 100; z++) {
    long double t = (lo + hi) / 2, mx = -1;
    bool ok = 1;
    for (auto [v, a] : m) {
      if (a.first + v * t < mx)
        ok = 0;
      mx = max(mx, a.second + v * t);
    }
    if (ok)
      hi = t;
    else
      lo = t;
  }
  cout << setprecision(15) << hi;
}
