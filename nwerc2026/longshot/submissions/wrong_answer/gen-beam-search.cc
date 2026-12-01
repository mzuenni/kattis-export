// Multi-order Pareto beam search (B = 512 across 55 deterministic item orderings).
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

constexpr int kB = 512, kOrd = 55;
struct State { uint32_t mask; int g; ll os; };

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; ll w, d; if (!(cin >> n >> w >> d)) return 0;
    vector<ll> s(n); for (ll& x : s) cin >> x;
    ll tot = accumulate(s.begin(), s.end(), 0LL), L = 2 * d;
    if (tot >= w) { cout << "1\n"; return 0; }
    if (ll(n + 1) * L + tot <= w) { cout << "0\n"; return 0; }

    vector<int> desc(n); iota(desc.begin(), desc.end(), 0);
    sort(desc.begin(), desc.end(), [&](int a, int b) { return s[a] != s[b] ? s[a] > s[b] : a < b; });
    vector<vector<ll>> ords(kOrd, vector<ll>(n));
    for (int i = 0; i < n; ++i) ords[0][i] = s[desc[i]], ords[1][i] = s[desc[n - 1 - i]];
    for (int l = 0, r = n - 1, p = 0; l <= r;) { ords[2][p++] = s[desc[l++]]; if (l <= r) ords[2][p++] = s[desc[r--]]; }
    mt19937_64 rng(0x517cc1b727220a95ULL);
    for (int k = 3; k < kOrd; ++k) {
        vector<int> sh = desc; shuffle(sh.begin(), sh.end(), rng);
        for (int i = 0; i < n; ++i) ords[k][i] = s[sh[i]];
    }

    uint32_t full = (1u << n) - 1u;
    vector<int> stamp(full + 1u, 0), pos_nxt(full + 1u, 0);
    int cur_st = 0;
    vector<State> beam, nxt; beam.reserve(kB); nxt.reserve(size_t(kB * n));
    unordered_map<ll, int> cache; cache.reserve(64);
    auto better = [](const State& a, const State& b) {
        return a.g != b.g ? a.g > b.g : (a.os != b.os ? a.os > b.os : a.mask > b.mask);
    };

    auto solve = [&](ll T) {
        if (T <= 0) return n;
        if (auto it = cache.find(T); it != cache.end()) return it->second;
        int best_g = 0;
        for (const auto& a : ords) {
            beam.assign(1, {0u, 0, 0});
            for (int step = 0; step < n - 1; ++step) {
                ++cur_st; nxt.clear();
                for (const auto& st : beam) for (uint32_t rem = full ^ st.mask; rem; rem &= rem - 1u) {
                    int b = countr_zero(rem); uint32_t nm = st.mask | (1u << b);
                    int ng = st.g; ll nos = st.os + a[n - 1 - b];
                    if (nos >= T) { ++ng; nos = 0; }
                    if (stamp[nm] != cur_st) { stamp[nm] = cur_st; pos_nxt[nm] = int(nxt.size()); nxt.push_back({nm, ng, nos}); }
                    else if (State& p = nxt[pos_nxt[nm]]; ng > p.g || (ng == p.g && nos > p.os)) { p.g = ng; p.os = nos; }
                }
                if (int(nxt.size()) > kB) { nth_element(nxt.begin(), nxt.begin() + kB, nxt.end(), better); nxt.resize(kB); }
                beam.swap(nxt);
            }
            for (const auto& st : beam) best_g = max(best_g, st.g + (st.os + a[n - 1 - countr_zero(full ^ st.mask)] >= T ? 1 : 0));
        }
        return cache[T] = best_g;
    };

    long double lo = 0.0L, hi = (long double)L;
    for (int it = 0; it < 60; ++it) {
        long double mid = 0.5L * (lo + hi);
        int g = solve(ll(ceill(mid)));
        if (g > 0 && (long double)(g + 1) * ((long double)L - mid) >= (long double)(w - tot)) lo = mid;
        else hi = mid;
    }
    cout << fixed << setprecision(15) << clamp(lo / (long double)L, 0.0L, 1.0L) << '\n';
}
