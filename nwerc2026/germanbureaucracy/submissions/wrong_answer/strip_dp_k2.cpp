// Strip DP with strips of height K = 2. Each strip is solved exactly; strips are glued
// conservatively, which loses the tight packings needed on chessboard-like inputs (< 25% kept).
// Strip DP heuristic: cut the map into horizontal strips of height K (last one shorter),
// solve each strip exactly with a broken-profile DP, and glue strips with a conservative rule
// that only looks at coarse categories of the two touching rows.
//
// Row category (computed with neighbours *inside the strip* only):
//   W = row contains water
//   T = row contains a land cell that already has a water neighbour ("touched", category (c))
//   L = row contains land (only needed for height-1 strips)
// Gluing upper bottom row B to lower top row U is allowed iff !(B.T && U.W) && !(U.T && B.W).
// Height-1 strips: the row also receives from above, so its effective T for the next join is
//   T || (row above has water && row has land).
#include <bits/stdc++.h>
using namespace std;
#define K 2

int h, w;
vector<string> g;

// flag bits: 1 top W, 2 top T, 4 bottom W, 8 bottom T, 16 land (height-1 strips only)
enum { TW = 1, TT = 2, BW = 4, BT = 8, LND = 16 };

// cell states in the profile: 0 = water, 1 = land with 0 water neighbours, 2 = land with 1
static int pw3[16];

inline int finFlags(int st, int r, int H) {
	int f = 0;
	if (r == 0) f |= (st == 0 ? TW : 0) | (st == 2 ? TT : 0) | (H == 1 && st != 0 ? LND : 0);
	if (r == H - 1) f |= (st == 0 ? BW : 0) | (st == 2 ? BT : 0);
	return f;
}

// Precomputed transition for placing cell (r, c) with choice x (1 = water) given profile prof:
// next profile (or -1 if invalid) and the flags contributed by the cell that gets finalised.
struct Tr { int np, af; };
// tabs[H] indexed by ((r * 2 + first) * P + prof) * 2 + x
static vector<Tr> tabs[K + 1];

const vector<Tr>& table(int H) {
	auto& t = tabs[H];
	if (!t.empty()) return t;
	int P = pw3[H];
	t.resize((size_t)H * 2 * P * 2);
	for (int r = 0; r < H; r++)
		for (int first = 0; first < 2; first++)
			for (int prof = 0; prof < P; prof++)
				for (int x = 0; x < 2; x++) {
					Tr res{-1, 0};
					int left = prof / pw3[r] % 3;
					int up = r > 0 ? prof / pw3[r - 1] % 3 : -1;
					int nl = left, nu = up, cell = -1;
					bool ok = true;
					if (x) {
						if (!first && nl != 0) { if (nl == 2) ok = false; nl = 2; }
						if (r > 0 && nu != 0) { if (nu == 2) ok = false; nu = 2; }
						cell = 0;
					} else {
						int cnt = (!first && left == 0) + (r > 0 && up == 0);
						if (cnt > 1) ok = false;
						cell = 1 + cnt;
					}
					if (ok) {
						res.np = prof + (cell - left) * pw3[r] + (r > 0 ? (nu - up) * pw3[r - 1] : 0);
						res.af = first ? 0 : finFlags(nl, r, H);
					}
					t[((r * 2 + first) * P + prof) * 2 + x] = res;
				}
	return t;
}

constexpr int NEG = INT_MIN / 4;

// Runs the DP on rows [r0, r0+H). Returns best[flags]. If target >= 0, also writes the
// optimal strip with final flags == target into out (only states with flags ⊆ target are kept).
template <int NF>
array<int, 32> runStripT(int r0, int H, int target, vector<string>* out) {
	const int P = pw3[H];
	const int NS = P * NF;
	const auto& T = table(H);
	const bool rec = target >= 0;
	static vector<int> cur, nxt;
	cur.assign(NS, NEG); nxt.resize(NS);
	vector<uint16_t> bp;
	if (rec) bp.assign((size_t)w * H * NS, 0);
	int init = 0;
	for (int r = 0; r < H; r++) init += pw3[r];
	cur[init * NF] = 0;
	int step = 0;
	for (int c = 0; c < w; c++) {
		const int first = c == 0;
		for (int r = 0; r < H; r++, step++) {
			fill(nxt.begin(), nxt.end(), NEG);
			const int nx = g[r0 + r][c] == '.' ? 2 : 1;
			const Tr* row = &T[(size_t)((r * 2 + first) * P) * 2];
			if (!rec) {
				for (int prof = 0; prof < P; prof++) {
					const int* __restrict src = &cur[prof * NF];
					if (src[0] < 0 && *max_element(src, src + NF) < 0) continue;
					for (int x = 0; x < nx; x++) {
						Tr t = row[prof * 2 + x];
						if (t.np < 0) continue;
						int* __restrict dst = &nxt[t.np * NF];
						if (t.af == 0) {
							for (int f = 0; f < NF; f++) dst[f] = max(dst[f], src[f] + x);
						} else {
							for (int f = 0; f < NF; f++) dst[f | t.af] = max(dst[f | t.af], src[f] + x);
						}
					}
				}
			} else {
				uint16_t* B = &bp[(size_t)step * NS];
				for (int prof = 0; prof < P; prof++) {
					for (int x = 0; x < nx; x++) {
						Tr t = row[prof * 2 + x];
						if (t.np < 0 || (t.af & ~target)) continue;
						for (int f = 0; f < NF; f++) {
							if (f & ~target) continue;
							int v = cur[prof * NF + f];
							if (v < 0) continue;
							int ns = t.np * NF + (f | t.af);
							if (v + x > nxt[ns]) { nxt[ns] = v + x; B[ns] = prof * NF + f; }
						}
					}
				}
			}
			swap(cur, nxt);
		}
	}
	array<int, 32> best; best.fill(-1);
	int bestState = -1;
	for (int s = 0; s < NS; s++) {
		if (cur[s] < 0) continue;
		int prof = s / NF, fl = s % NF;
		for (int r = 0; r < H; r++) fl |= finFlags(prof / pw3[r] % 3, r, H);
		if (cur[s] > best[fl]) {
			best[fl] = cur[s];
			if (fl == target) bestState = s;
		}
	}
	if (rec) {
		int s = bestState;
		for (int st = w * H - 1; st >= 0; st--) {
			int c = st / H, r = st % H;
			(*out)[r0 + r][c] = (s / NF / pw3[r] % 3 == 0) ? '.' : '#';
			s = bp[(size_t)st * NS + s];
		}
	}
	return best;
}

array<int, 32> runStrip(int r0, int H, int target, vector<string>* out) {
	return H == 1 ? runStripT<32>(r0, H, target, out) : runStripT<16>(r0, H, target, out);
}

int main() {
	pw3[0] = 1;
	for (int i = 1; i < 16; i++) pw3[i] = pw3[i - 1] * 3;
	cin >> h >> w;
	g.resize(h);
	for (auto& s : g) cin >> s;

	vector<int> r0s, Hs;
	for (int r = 0; r < h; r += K) { r0s.push_back(r); Hs.push_back(min(K, h - r)); }
	int S = r0s.size();

	// outer DP over strips; state = (bottom W, effective bottom T) as 2 bits
	vector<array<int, 4>> dp(S);
	vector<array<pair<int, int>, 4>> par(S); // (prev state, strip flags)
	for (int s = 0; s < S; s++) {
		auto best = runStrip(r0s[s], Hs[s], -1, nullptr);
		dp[s].fill(-1);
		for (int ps = 0; ps < 4; ps++) {
			int pv = s == 0 ? (ps == 0 ? 0 : -1) : dp[s - 1][ps];
			if (pv < 0) continue;
			bool pW = ps & 1, pT = ps & 2;
			for (int fl = 0; fl < 32; fl++) {
				if (best[fl] < 0) continue;
				bool tW = fl & TW, tT = fl & TT;
				if ((pT && tW) || (tT && pW)) continue;
				bool bW = fl & BW, bT = fl & BT;
				if (Hs[s] == 1 && pW && (fl & LND)) bT = true;
				int ns = bW | (bT << 1);
				if (pv + best[fl] > dp[s][ns]) { dp[s][ns] = pv + best[fl]; par[s][ns] = {ps, fl}; }
			}
		}
	}
	int st = max_element(dp[S - 1].begin(), dp[S - 1].end()) - dp[S - 1].begin();
	vector<string> out(h, string(w, '#'));
	for (int s = S - 1; s >= 0; s--) {
		auto [ps, fl] = par[s][st];
		runStrip(r0s[s], Hs[s], fl, &out);
		st = ps;
	}
	string buf;
	for (auto& r : out) buf += r, buf += '\n';
	fwrite(buf.data(), 1, buf.size(), stdout);
}
