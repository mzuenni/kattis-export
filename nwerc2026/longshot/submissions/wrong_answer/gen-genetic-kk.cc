// Karmarkar-Karp + GA on partition-minima (P=512, E=32, budget=1240 gens).
#include <algorithm>
#include <bit>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;

constexpr int kN = 18, kPop = 512, kElite = 32, kGen = 1240;
struct Indiv { int k = 0; uint32_t mask[kN]{}; ll sum[kN]{}; uint8_t bin[kN]{}; };
int minBin(const Indiv& p) { return int(min_element(p.sum, p.sum + p.k) - p.sum); }
void canon(Indiv& p) {
    pair<ll, uint32_t> b[kN];
    for (int i = 0; i < p.k; ++i) b[i] = {p.sum[i], p.mask[i]};
    sort(b, b + p.k);
    for (int i = 0; i < p.k; ++i) {
        p.sum[i] = b[i].first; p.mask[i] = b[i].second;
        for (uint32_t m = p.mask[i]; m; m &= m - 1) p.bin[countr_zero(m)] = uint8_t(i);
    }
}
void polish(Indiv& p, const ll* s) {
    for (int st = 0; st < 12; ++st) {
        int a = minBin(p), bj = -1, bu = -1, bv = -1; ll ca = p.sum[a], best = ca;
        for (int j = 0; j < p.k; ++j) if (j != a && p.sum[j] > ca && popcount(p.mask[j]) > 1)
            for (uint32_t m = p.mask[j]; m; m &= m - 1) if (int u = countr_zero(m); min(ca + s[u], p.sum[j] - s[u]) > best)
                best = min(ca + s[u], p.sum[j] - s[u]), bj = j, bu = u;
        if (bj >= 0) { p.mask[bj] ^= 1u << bu; p.sum[bj] -= s[bu]; p.mask[a] |= 1u << bu; p.sum[a] += s[bu]; continue; }
        for (int j = 0; j < p.k; ++j) if (j != a && p.sum[j] > ca)
            for (uint32_t ma = p.mask[a]; ma; ma &= ma - 1) for (uint32_t mj = p.mask[j]; mj; mj &= mj - 1) {
                int u = countr_zero(ma), v = countr_zero(mj); ll d = s[v] - s[u];
                if (d > 0 && min(ca + d, p.sum[j] - d) > best) best = min(ca + d, p.sum[j] - d), bj = j, bu = u, bv = v;
            }
        if (bj < 0) break;
        uint32_t ba = 1u << bu, bb = 1u << bv; ll d = s[bv] - s[bu];
        p.mask[a] = (p.mask[a] ^ ba) | bb; p.mask[bj] = (p.mask[bj] ^ bb) | ba; p.sum[a] += d; p.sum[bj] -= d;
    }
    canon(p);
    if (p.k >= 3) {
        int bj = -1, bu = -1, bv = -1; ll ca = p.sum[1], best = ca;
        for (int j = 2; j < p.k; ++j) if (p.sum[j] > ca)
            for (uint32_t ma = p.mask[1]; ma; ma &= ma - 1) for (uint32_t mj = p.mask[j]; mj; mj &= mj - 1) {
                int u = countr_zero(ma), v = countr_zero(mj); ll d = s[v] - s[u];
                if (d > 0 && min(ca + d, p.sum[j] - d) > best) best = min(ca + d, p.sum[j] - d), bj = j, bu = u, bv = v;
            }
        if (bj >= 0) { uint32_t ba = 1u << bu, bb = 1u << bv; ll d = s[bv] - s[bu]; p.mask[1] = (p.mask[1] ^ ba) | bb; p.mask[bj] = (p.mask[bj] ^ bb) | ba; p.sum[1] += d; p.sum[bj] -= d; canon(p); }
    }
}
Indiv initList(const int* ord, int n, int k, const ll* s) {
    Indiv p; p.k = k;
    for (int i = 0; i < k; ++i) p.mask[i] = 1u << ord[i], p.sum[i] = s[ord[i]], p.bin[ord[i]] = uint8_t(i);
    for (int i = k; i < n; ++i) { int b = minBin(p); p.mask[b] |= 1u << ord[i]; p.sum[b] += s[ord[i]]; p.bin[ord[i]] = uint8_t(b); }
    return p;
}
Indiv initKK(int n, int k, const ll* s, mt19937_64* rng) {
    struct Node { ll sum[kN]{}; uint32_t mask[kN]{}; ll sc = 0; };
    vector<Node> v(n);
    for (int i = 0; i < n; ++i) v[i].sum[k - 1] = s[i], v[i].mask[k - 1] = 1u << i, v[i].sc = rng ? ll(double(s[i]) * uniform_real_distribution<double>(0.85, 1.15)(*rng)) : s[i];
    auto pop = [&]() { size_t idx = 0; for (size_t i = 1; i < v.size(); ++i) if (v[i].sc > v[idx].sc) idx = i; Node r = v[idx]; v[idx] = v.back(); v.pop_back(); return r; };
    while (v.size() > 1) {
        Node a = pop(), b = pop(), m; pair<ll, uint32_t> tmp[kN];
        for (int r = 0; r < k; ++r) tmp[r] = {a.sum[r] + b.sum[k - 1 - r], a.mask[r] | b.mask[k - 1 - r]};
        sort(tmp, tmp + k);
        for (int r = 0; r < k; ++r) m.sum[r] = tmp[r].first, m.mask[r] = tmp[r].second;
        m.sc = rng ? ll(double(m.sum[k - 1] - m.sum[0]) * uniform_real_distribution<double>(0.90, 1.10)(*rng)) : (m.sum[k - 1] - m.sum[0]);
        v.push_back(m);
    }
    Indiv p; p.k = k; copy(v[0].sum, v[0].sum + k, p.sum); copy(v[0].mask, v[0].mask + k, p.mask); canon(p);
    return p;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; ll w, d; if (!(cin >> n >> w >> d)) return 0;
    ll s[kN]{}; for (int i = 0; i < n; ++i) cin >> s[i];
    sort(s, s + n, greater<ll>()); ll tot = accumulate(s, s + n, 0LL);
    if (tot >= w) { cout << "1\n"; return 0; }
    if (ll(n + 1) * 2 * d + tot <= w) { cout << "0\n"; return 0; }
    mt19937_64 rng(0x243f6a8885a308d3ULL);
    int lpt[kN], ord[kN]; iota(lpt, lpt + n, 0);
    ll best_mk[kN + 1]{}, ub[kN + 1]{}; best_mk[1] = tot; best_mk[n] = s[n - 1];
    auto eval = [&](int k, ll mk) { return max((long double)(2 * d - mk), (long double)(w - tot) / (k + 1)); };
    long double best_u = 2.0L * d;
    for (int k = 2; k < n; ++k) { Indiv a = initList(lpt, n, k, s), b = initKK(n, k, s, nullptr); polish(a, s); polish(b, s); best_mk[k] = max(a.sum[0], b.sum[0]); }
    for (int k = 1; k <= n; ++k) best_u = min(best_u, eval(k, best_mk[k]));
    vector<int> act;
    for (int k = 2; k < n; ++k) {
        ub[k] = tot / k; for (int r = 1; r < k; ++r) ub[k] = min(ub[k], accumulate(s + r, s + n, 0LL) / (k - r));
        if (ub[k] > best_mk[k] && eval(k, ub[k]) < best_u - 1e-15L) act.push_back(k);
    }
    int gens = act.empty() ? 0 : max(240, min(kGen, (6 * kGen) / int(act.size())));
    vector<Indiv> pop(kPop), npop(kPop);
    for (int k : act) if (eval(k, ub[k]) < best_u - 1e-15L) {
        for (int p = 0; p < kPop; ++p) {
            if (p == 0) pop[p] = initList(lpt, n, k, s);
            else if (p < 64) pop[p] = initKK(n, k, s, p == 1 ? nullptr : &rng);
            else if (p < 320) {
                pair<double, int> key[kN]; uniform_real_distribution<double> dist(0.70, 1.30);
                for (int i = 0; i < n; ++i) key[i] = {double(s[i]) * dist(rng), i};
                sort(key, key + n, greater<>()); for (int i = 0; i < n; ++i) ord[i] = key[i].second;
                pop[p] = initList(ord, n, k, s);
            } else { copy(lpt, lpt + n, ord); shuffle(ord, ord + n, rng); pop[p] = initList(ord, n, k, s); }
            polish(pop[p], s);
        }
        auto better = [&](const Indiv& a, const Indiv& b) { return lexicographical_compare(b.sum, b.sum + k, a.sum, a.sum + k); };
        for (int gen = 0; gen < gens; ++gen) {
            sort(pop.begin(), pop.end(), better); best_mk[k] = max(best_mk[k], pop[0].sum[0]);
            if (best_mk[k] >= ub[k]) break;
            for (int e = 0; e < kElite; ++e) npop[e] = pop[e];
            for (int c = kElite; c < kPop; ++c) {
                int i1 = int(min(rng() % kPop, rng() % kPop)), i2 = int(min(rng() % kPop, rng() % kPop)); if (i2 == i1) i2 = (i1 + 1) % kPop;
                Indiv ch; ch.k = k; uint64_t bits = rng();
                for (int i = 0; i < n; ++i) { int b = int((bits >> i) & 1ULL ? pop[i1].bin[i] : pop[i2].bin[i]); ch.bin[i] = uint8_t(b); ch.mask[b] |= 1u << i; ch.sum[b] += s[i]; }
                if (rng() % 4ULL && n > k) {
                    int st = int(rng() % uint64_t(n));
                    if ((rng() & 1ULL) == 0) { for (int off = 0; off < n; ++off) if (int u = (st + off) % n, b1 = ch.bin[u]; popcount(ch.mask[b1]) >= 2) { int b2 = int(rng() % uint64_t(k - 1)); if (b2 >= b1) ++b2; ch.mask[b1] ^= 1u << u; ch.sum[b1] -= s[u]; ch.mask[b2] |= 1u << u; ch.sum[b2] += s[u]; ch.bin[u] = uint8_t(b2); break; } }
                    else for (int off = 0, b1 = ch.bin[st], s2 = int(rng() % uint64_t(n)); off < n; ++off) if (int v = (s2 + off) % n, b2 = ch.bin[v]; b2 != b1) {
                        uint32_t bu = 1u << st, bv = 1u << v; ch.mask[b1] = (ch.mask[b1] ^ bu) | bv; ch.mask[b2] = (ch.mask[b2] ^ bv) | bu; ch.sum[b1] += s[v] - s[st]; ch.sum[b2] += s[st] - s[v]; ch.bin[st] = uint8_t(b2); ch.bin[v] = uint8_t(b1); break;
                    }
                }
                polish(ch, s); npop[c] = ch;
            }
            pop.swap(npop);
        }
        for (const auto& ind : pop) best_mk[k] = max(best_mk[k], ind.sum[0]);
        best_u = min(best_u, eval(k, best_mk[k]));
    }
    cout << fixed << setprecision(15) << clamp(1.0L - best_u / (2.0L * d), 0.0L, 1.0L) << '\n';
}
