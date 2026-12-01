// Multi-pass randomized/perturbed subset-greedy heuristic (55 passes over 2^n sums).
#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <unordered_map>
#include <vector>
using namespace std;
using ll = long long;

constexpr int kPasses = 55;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; ll w, d; if (!(cin >> n >> w >> d)) return 0;
    vector<ll> s(n); for (ll& x : s) cin >> x;
    sort(s.rbegin(), s.rend());
    ll tot = accumulate(s.begin(), s.end(), 0LL), L = 2 * d;
    if (tot >= w) { cout << "1\n"; return 0; }
    if (ll(n + 1) * L + tot <= w) { cout << "0\n"; return 0; }

    uint32_t full = (1u << n) - 1u;
    vector<ll> sub_sum(full + 1u, 0), noisy(full + 1u, 0);
    vector<uint8_t> pop(full + 1u, 0);
    for (uint32_t m = 1; m <= full; ++m) {
        int b = countr_zero(m); uint32_t prev = m ^ (1u << b);
        sub_sum[m] = sub_sum[prev] + s[b];
        pop[m] = uint8_t(pop[prev] + 1);
    }

    mt19937_64 rng(0x6c62272e07bb0142ULL);
    vector<vector<ll>> wts(kPasses, vector<ll>(n));
    for (int p = 2; p < kPasses; ++p) {
        uniform_real_distribution<double> dist(0.75, 1.25);
        for (int i = 0; i < n; ++i) wts[p][i] = max(1LL, ll(double(s[i]) * dist(rng)));
    }

    unordered_map<ll, int> cache; cache.reserve(64);
    auto solve = [&](ll T) {
        if (T <= 0) return n;
        if (auto it = cache.find(T); it != cache.end()) return it->second;
        int best_g = 0;
        for (int p = 0; p < kPasses; ++p) {
            if (p >= 2) {
                for (uint32_t m = 1; m <= full; ++m) {
                    int b = countr_zero(m);
                    noisy[m] = noisy[m ^ (1u << b)] + wts[p][b];
                }
            }
            uint32_t rem = full; int groups = 0;
            while (rem && sub_sum[rem] >= T) {
                ll bsc = (p < 2 ? sub_sum[rem] : noisy[rem]) + 1, bs = sub_sum[rem] + 1;
                int bpop = (p == 1 ? -1 : n + 1); uint32_t bsub = 0;
                for (uint32_t sub = rem; sub; sub = (sub - 1u) & rem) if (ll cs = sub_sum[sub]; cs >= T) {
                    ll csc = (p < 2 ? cs : noisy[sub]);
                    int cpop = (p == 1 ? -int(pop[sub]) : int(pop[sub]));
                    if (csc < bsc || (csc == bsc && (cs < bs || (cs == bs && cpop < bpop)))) {
                        bsc = csc; bs = cs; bpop = cpop; bsub = sub;
                    }
                }
                if (!bsub) break;
                rem ^= bsub; ++groups;
            }
            best_g = max(best_g, groups);
        }
        return cache[T] = best_g;
    };

    long double lo = 0.0L, hi = (long double)L;
    for (int it = 0; it < 70; ++it) {
        long double mid = 0.5L * (lo + hi);
        int g = solve(ll(ceill(mid)));
        if (g > 0 && (long double)(g + 1) * ((long double)L - mid) >= (long double)(w - tot)) lo = mid;
        else hi = mid;
    }
    cout << fixed << setprecision(15) << clamp(lo / (long double)L, 0.0L, 1.0L) << '\n';
}
