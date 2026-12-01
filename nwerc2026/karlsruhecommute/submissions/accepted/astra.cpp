#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
int main() {
  int n, m, k;
  cin >> n >> m >> k;
  vector<int> p(n);
  iota(p.begin(), p.end(), 0);
  function<int(int)> f = [&](int x) { return p[x] == x ? x : p[x] = f(p[x]); };
  while (m--) {
    int s;
    cin >> s;
    vector<int> a(s);
    for (int &x : a) {
      cin >> x;
      --x;
    }
    int g = gcd(k, 2 * (s - 1));
    vector<int> r(g, -1);
    for (int i = 0; i < s; i++) {
      int c = min(i % g, (g - i % g) % g);
      if (r[c] < 0)
        r[c] = a[i];
      else
        p[f(a[i])] = f(r[c]);
    }
  }
  cout << (f(0) == f(n - 1) ? "possible" : "impossible");
}
