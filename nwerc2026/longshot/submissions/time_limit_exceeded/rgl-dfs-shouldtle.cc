#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

/** DFS with Branch-and-Bound to find maximum number of groups each having a sum >= T. */
bool dfs(int idx, int bins_done, long long curr_sum, int k_target, long long T,
     long long need_sum, const vector<long long>& s, vector<bool>& used) {
  // PASS if we successfully formed the required number of components
  if (bins_done >= k_target) return true;

  // FAIL if total available sum remaining cannot possibly build the remaining bins.
  if (bins_done + (curr_sum + need_sum) / T < k_target) return false;

  long long last_skipped = -1;
  int n = s.size();

  for (int i = idx; i < n; ++i) {
    if (used[i]) continue;

    // Pruning: Skip duplicate element branches
    if (s[i] == last_skipped) continue;

    // Pruning: If this item is too small to even help the bin close given the rest of the skills
    if (curr_sum + s[i] < T && curr_sum + s[i] + (need_sum - s[i]) < T) {
      continue;
    }

    bool ok = false;
    used[i] = true;
    { // Recurse:
      long long next_sum = curr_sum + s[i];
      if (next_sum >= T) {
        // Bin completed! Move to next bin, starting search index from 0.
        ok = dfs(0, bins_done + 1, 0, k_target, T, need_sum - s[i], s, used);
      } else {
        // Continue the current bin, searching only higher indices to break symmetry.
        ok = dfs(i + 1, bins_done, next_sum, k_target, T, need_sum - s[i], s, used);
      }
    }
    used[i] = false;
    if (ok) return true;

    last_skipped = s[i];

    // Pruning: If we are starting a brand new empty bin (curr_sum == 0) and the largest available
    // item s[i] does not create a valid configuration, then nothing else can either.
    if (curr_sum == 0) {
      break;
    }
  }

  return false;
}

bool check(double p, int n, long long w, long long L, long long s_sum, const vector<long long>& s) {
  if (p <= 0.0) return true;

  double M = p * (double)L;
  double gap_rem = (double)(w - s_sum);
  double denom = (double)L - M;
  if (denom <= 0.0) return false;

  // k_min: Minimum components required to satisfy w - s_sum <= (k + 1)(L - M)
  double req_k_plus_1 = gap_rem / denom;
  long long k_min = (long long)ceil(req_k_plus_1 - 1.0 - 1e-11);
  if (k_min < 1) k_min = 1;
  if (k_min > n) return false;

  // T: target sum of each component
  long long T = (long long)ceil(M - 1e-11);
  if (T <= 0) return true;
  if (s_sum < k_min * T) return false;

  vector<bool> used(n, false);
  return dfs(0, 0, 0, k_min, T, s_sum, s, used);
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);

  int n;
  long long w, d;
  if (!(cin>>n>>w>>d)) return 0;

  vector<long long> s(n);
  for (int i = 0; i < n; ++i) {
    cin>>s[i];
  }
  sort(s.rbegin(), s.rend());
  long long s_sum=accumulate(s.begin(),s.end(),0ll);

  long long L = 2 * d;

  // Trivial if total skill can completely tile the court
  if (s_sum >= w) {
    cout<<fixed<<setprecision(10)<<1.0<<"\n";
    return 0;
  }

  double low = 0.0, high = 1.0;
  // 80 iterations guarantee precision to the limits of 64-bit float representations
  for (int iter = 0; iter < 80; ++iter) {
    double mid = (low + high) * 0.5;
    if (check(mid, n, w, L, s_sum, s)) {
      low = mid;
    } else {
      high = mid;
    }
  }

  cout<<fixed<<setprecision(10)<<low<<"\n";
  return 0;
}

