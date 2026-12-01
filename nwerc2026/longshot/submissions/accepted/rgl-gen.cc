#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

vector<uint64_t> dp;

bool check(double p, int n, long long w, long long L, long long ssum, const vector<long long>& s) {
  if (p <= 0.0) return true;

  double M = p * (double)L;
  double gap_rem = (double)(w - ssum);
  double denom = (double)L - M;
  if (denom <= 0.0) return false;

  // Minimum number of components required to satisfy gap constraints
  double req_k_plus_1 = gap_rem / denom;
  if (req_k_plus_1 > n + 1.5) return false;
  long long k_min = (long long)ceil(req_k_plus_1 - 1.0 - 1e-11);
  if (k_min < 1) k_min = 1;
  if (k_min > n) return false;

  // Player skills are integers; each component must have sum >= ceil(M)
  long long T = (long long)ceil(M - 1e-11);
  if (T <= 0) return true;
  if (ssum < k_min * T) return false;

  int num_masks = 1<<n;
  dp.assign(num_masks,0ll);

  for (int32_t mask = 0; mask < num_masks; ++mask) {
    uint64_t cur = dp[mask];
    uint32_t b = (uint32_t)(cur>>32);
    uint32_t c = (uint32_t)(cur & 0xFFFFFFFFULL);

    int unset = (num_masks - 1) ^ mask;
    while (unset > 0) {
      int i = __builtin_ctz(unset);
      unset &= unset - 1;

      int nxt = mask | (1<<i);
      uint64_t nc = (uint64_t)c + s[i];
      uint32_t nb = b;

      if (nc >= (uint64_t)T) {
        nb++;
        nc = 0;
        if (nb >= (uint32_t)k_min) return true;
      }

      uint64_t cand = ((uint64_t)nb<<32) | nc;
      if (cand > dp[nxt]) {
        dp[nxt] = cand;
      }
    }
  }

  return ((dp[num_masks - 1]>>32) >= (uint32_t)k_min);
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);

  int n;
  long long w, d;
  if (!(cin>>n>>w>>d)) return 0;

  vector<long long> s(n);
  for (auto &i: s) cin>>i;
  sort(s.rbegin(),s.rend());
  long long ssum=accumulate(s.begin(),s.end(),0LL);

  if (ssum >= w) {
    cout<<"1"<<endl;
    return 0;
  }

  double low = 0.0, high = 1.0;
  for (int iter = 0; iter < 80; ++iter) {
    double mid = (low + high) * 0.5;
    if (check(mid, n, w, 2*d, ssum, s)) {
      low = mid;
    } else {
      high = mid;
    }
  }

  cout<<setprecision(10)<<low<<endl;
  return 0;
}

