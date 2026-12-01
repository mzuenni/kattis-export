// Partition-minima ILS hill climber (1-move, swaps, <=12-item Kempe, 2600x16 ILS).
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

constexpr int kN = 18, kKempe = 12, kRestarts = 2600, kKicks = 16;
struct Part { int k = 0; uint32_t mask[kN]{}; ll sum[kN]{}; };
int minBin(const Part& p) { return int(min_element(p.sum, p.sum + p.k) - p.sum); }
bool lexCmp(const Part& a, const Part& b, bool allow_eq) {
    ll sa[kN], sb[kN]; copy(a.sum, a.sum + a.k, sa); copy(b.sum, b.sum + b.k, sb);
    sort(sa, sa + a.k); sort(sb, sb + b.k);
    for (int i = 0; i < a.k; ++i) if (sa[i] != sb[i]) return sa[i] > sb[i];
    return allow_eq;
}
bool step2(Part& p, int a, const ll* s, int mode) {
    ll ca = p.sum[a], best = ca, bd = 0; int bj = -1, ia[kN], ij[kN], na = 0; uint32_t ba = 0, bb = 0;
    for (uint32_t m = p.mask[a]; m; m &= m - 1) ia[na++] = countr_zero(m);
    for (int j = 0; j < p.k; ++j) if (j != a && p.sum[j] > ca) {
        int nj = 0; for (uint32_t m = p.mask[j]; m; m &= m - 1) ij[nj++] = countr_zero(m);
        if (mode == 0 && nj > 1) { for (int y = 0; y < nj; ++y) if (ll d = s[ij[y]], nm = min(ca + d, p.sum[j] - d); nm > best) best = nm, bj = j, bd = d, ba = 0, bb = 1u << ij[y]; }
        else if (mode == 1) { for (int x = 0; x < na; ++x) for (int y = 0; y < nj; ++y) if (ll d = s[ij[y]] - s[ia[x]], nm = min(ca + d, p.sum[j] - d); d > 0 && nm > best) best = nm, bj = j, bd = d, ba = 1u << ia[x], bb = 1u << ij[y]; }
        else if (mode == 2) {
            for (int x = 0; x < na; ++x) for (int y = 0; y < nj; ++y) for (int z = y + 1; z < nj; ++z)
                if (ll d = s[ij[y]] + s[ij[z]] - s[ia[x]], nm = min(ca + d, p.sum[j] - d); d > 0 && nm > best) best = nm, bj = j, bd = d, ba = 1u << ia[x], bb = (1u << ij[y]) | (1u << ij[z]);
            for (int x = 0; x < na; ++x) for (int y = x + 1; y < na; ++y) for (int z = 0; z < nj; ++z)
                if (ll d = s[ij[z]] - s[ia[x]] - s[ia[y]], nm = min(ca + d, p.sum[j] - d); d > 0 && nm > best) best = nm, bj = j, bd = d, ba = (1u << ia[x]) | (1u << ia[y]), bb = 1u << ij[z];
        }
    }
    if (bj < 0) return false;
    p.mask[a] = (p.mask[a] ^ ba) | bb; p.mask[bj] = (p.mask[bj] ^ bb) | ba; p.sum[a] += bd; p.sum[bj] -= bd;
    return true;
}
bool kempe(Part& p, int a, int b, const ll* s) {
    ll best = min(p.sum[a], p.sum[b]), tot = p.sum[a] + p.sum[b];
    uint32_t pool = p.mask[a] | p.mask[b]; int m = popcount(pool);
    if (tot / 2 <= best || m < 2 || m > kKempe) return false;
    int it[kKempe], idx = 0, half = 1 << (m - 1), bsub = -1; ll w[kKempe], ss[1 << (kKempe - 1)];
    for (uint32_t t = pool; t; t &= t - 1) it[idx] = countr_zero(t), w[idx] = s[it[idx]], ++idx;
    if (min(ss[0] = w[0], tot - w[0]) > best) best = min(w[0], tot - w[0]), bsub = 0;
    for (int sub = 1; sub < half; ++sub) {
        int z = countr_zero(uint32_t(sub)); ll s0 = ss[sub] = ss[sub ^ (1 << z)] + w[z + 1];
        if (sub + 1 < half && min(s0, tot - s0) > best) { best = min(s0, tot - s0); bsub = sub; if (best == tot / 2) break; }
    }
    if (bsub < 0) return false;
    uint32_t ma = 1u << it[0];
    for (int z = 0; z < m - 1; ++z) if ((bsub >> z) & 1) ma |= 1u << it[z + 1];
    p.mask[a] = ma; p.sum[a] = ss[bsub]; p.mask[b] = pool ^ ma; p.sum[b] = tot - ss[bsub];
    return true;
}
void localSearch(Part& p, const ll* s) {
    for (int ord[kN];;) {
        int a = minBin(p);
        if (step2(p, a, s, 0) || step2(p, a, s, 1) || step2(p, a, s, 2)) continue;
        bool imp = false;
        for (int j = 0; j < p.k && !imp; ++j) if (j != a) imp = kempe(p, a, j, s);
        if (imp) continue;
        iota(ord, ord + p.k, 0); sort(ord, ord + p.k, [&](int x, int y) { return p.sum[x] < p.sum[y]; });
        for (int ia = 0; ia < p.k && !imp; ++ia) for (int ib = p.k - 1; ib > ia && !imp; --ib) {
            int x = ord[ia], y = ord[ib];
            imp = kempe(p, x, y, s) || (popcount(p.mask[x] | p.mask[y]) > kKempe && (step2(p, x, s, 0) || step2(p, x, s, 1) || step2(p, x, s, 2)));
        }
        if (!imp) break;
    }
}
Part listSched(const int* ord, int n, int k, const ll* s) {
    Part p; p.k = k;
    for (int i = 0; i < k; ++i) p.mask[i] = 1u << ord[i], p.sum[i] = s[ord[i]];
    for (int i = k; i < n; ++i) { int b = minBin(p); p.mask[b] |= 1u << ord[i]; p.sum[b] += s[ord[i]]; }
    return p;
}
void ilsKick(Part& p, int n, const ll* s, mt19937_64& rng) {
    if (p.k < 2 || n <= p.k) return;
    auto kth = [](uint32_t m, int k) { while (k--) m &= m - 1; return countr_zero(m); };
    for (int step = 0, mv = 2 + int(rng() & 1); step < mv; ++step) {
        int b1 = int(rng() % uint64_t(p.k)), b2 = int(rng() % uint64_t(p.k - 1)); if (b2 >= b1) ++b2;
        int c1 = popcount(p.mask[b1]), c2 = popcount(p.mask[b2]); if (!c1 || !c2) continue;
        int u = kth(p.mask[b1], int(rng() % uint64_t(c1)));
        if (c1 >= 2 && (rng() & 3ULL) == 0) { p.mask[b1] ^= 1u << u; p.sum[b1] -= s[u]; p.mask[b2] |= 1u << u; p.sum[b2] += s[u]; }
        else {
            int v = kth(p.mask[b2], int(rng() % uint64_t(c2))); uint32_t bu = 1u << u, bv = 1u << v;
            p.mask[b1] = (p.mask[b1] ^ bu) | bv; p.mask[b2] = (p.mask[b2] ^ bv) | bu; p.sum[b1] += s[v] - s[u]; p.sum[b2] += s[u] - s[v];
        }
    }
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; ll w, d; if (!(cin >> n >> w >> d)) return 0;
    ll s[kN]{}; for (int i = 0; i < n; ++i) cin >> s[i];
    sort(s, s + n, greater<ll>()); ll tot = accumulate(s, s + n, 0LL);
    if (tot >= w) { cout << "1\n"; return 0; }
    if (ll(n + 1) * 2 * d + tot <= w) { cout << "0\n"; return 0; }

    mt19937_64 rng(0x9e3779b97f4a7c15ULL);
    int lpt[kN], ord[kN]; iota(lpt, lpt + n, 0);
    ll best_mk[kN + 1]{}, ub[kN + 1]{}; best_mk[1] = tot; best_mk[n] = s[n - 1];
    auto eval = [&](int k, ll mk) { return max((long double)(2 * d - mk), (long double)(w - tot) / (k + 1)); };
    long double best_u = 2.0L * d;
    for (int k = 2; k < n; ++k) { Part p = listSched(lpt, n, k, s); localSearch(p, s); best_mk[k] = p.sum[minBin(p)]; }
    for (int k = 1; k <= n; ++k) best_u = min(best_u, eval(k, best_mk[k]));

    vector<int> act;
    for (int k = 2; k < n; ++k) {
        ub[k] = tot / k; for (int r = 1; r < k; ++r) ub[k] = min(ub[k], accumulate(s + r, s + n, 0LL) / (k - r));
        if (ub[k] > best_mk[k] && eval(k, ub[k]) < best_u - 1e-15L) act.push_back(k);
    }
    int reps = act.empty() ? 0 : max(1, kRestarts / int(act.size()));
    for (int k : act) if (eval(k, ub[k]) < best_u - 1e-15L) {
        Part gbest = listSched(lpt, n, k, s); localSearch(gbest, s);
        for (int r = 0; r < reps && best_mk[k] < ub[k]; ++r) {
            Part cur;
            if (r % 3 == 0) {
                pair<double, int> key[kN]; uniform_real_distribution<double> dist(0.70, 1.30);
                for (int i = 0; i < n; ++i) key[i] = {double(s[i]) * dist(rng), i};
                sort(key, key + n, greater<>()); for (int i = 0; i < n; ++i) ord[i] = key[i].second;
                cur = listSched(ord, n, k, s);
            } else if (r % 3 == 1) {
                copy(lpt, lpt + n, ord); shuffle(ord, ord + n, rng); cur.k = k;
                ll tgt = max(1LL, ll(double(ub[k]) * uniform_real_distribution<double>(0.85, 1.00)(rng)));
                for (int pos = 0, b = 0; pos < n; ++pos) {
                    int u = ord[pos], emp = k - b - (b < k && cur.mask[b] != 0);
                    if (b < k - 1 && cur.mask[b] && n - pos == emp) ++b;
                    int dst = (b < k) ? b : minBin(cur); cur.mask[dst] |= 1u << u; cur.sum[dst] += s[u];
                    if (b < k && cur.sum[b] >= tgt && b + 1 < k && n - pos - 1 >= k - b - 1) ++b;
                }
            } else { copy(lpt, lpt + n, ord); shuffle(ord, ord + n, rng); cur = listSched(ord, n, k, s); }
            auto chk = [&](const Part& x) { if (lexCmp(x, gbest, false)) { gbest = x; best_mk[k] = max(best_mk[k], x.sum[minBin(x)]); } };
            localSearch(cur, s); chk(cur);
            for (int st = 0; st < kKicks && best_mk[k] < ub[k]; ++st) {
                Part cand = cur; ilsKick(cand, n, s, rng); localSearch(cand, s);
                if (lexCmp(cand, cur, true)) { cur = cand; chk(cand); }
            }
        }
        best_u = min(best_u, eval(k, best_mk[k]));
    }
    cout << fixed << setprecision(15) << clamp(1.0L - best_u / (2.0L * d), 0.0L, 1.0L) << '\n';
}
