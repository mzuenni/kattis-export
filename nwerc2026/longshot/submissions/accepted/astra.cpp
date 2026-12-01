#include <iomanip>
#include <iostream>
#include <vector>
using namespace std;
int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n;
  long long w, d;
  cin >> n >> w >> d;
  vector<long long> s(n);
  long long total = 0;
  for (auto &v : s) {
    cin >> v;
    total += v;
  }
  if (total >= w) {
    cout << "1\n";
    return 0;
  }
  int N = 1 << n;
  vector<int> groups(N);
  vector<long long> rem(N);
  double lo = 0, hi = 2. * d;
  for (int iter = 0; iter < 48; iter++) {
    double q = (lo + hi) / 2;
    groups[0] = 0;
    rem[0] = 0;
    for (int mask = 1; mask < N; mask++) {
      int bc = -1;
      long long br = -1;
      for (int bits = mask; bits; bits &= bits - 1) {
        int b = __builtin_ctz((unsigned)bits), prev = mask ^ (1 << b);
        int c = groups[prev];
        long long r = rem[prev] + s[b];
        if (r >= q) {
          ++c;
          r = 0;
        }
        if (c > bc || (c == bc && r > br)) {
          bc = c;
          br = r;
        }
      }
      groups[mask] = bc;
      rem[mask] = br;
    }
    if ((groups[N - 1] + 1) * (2. * d - q) >= w - total)
      lo = q;
    else
      hi = q;
  }
  cout << setprecision(15) << lo / (2. * d) << '\n';
}
