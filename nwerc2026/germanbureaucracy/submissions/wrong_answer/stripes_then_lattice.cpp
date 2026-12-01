// Two heuristics with a check in between: (1) every third row stays water (".#." is repaired to
// ".##"), then water is put back greedily in random order. (2) If that keeps less than 25%: keep
// the cells with y even and (x + y) % 4 == 0, which is optimal on a chessboard (best of the 8
// translates), then put water back greedily in random order.
// Wrong: neither part has a guarantee. Stripes fail on chessboards, and the lattice only fits one
// half of a chessboard whose two halves have different parity.
// Note: the verdict depends on the fixed seed. With other seeds this passes chess-fault about one
// time in three.
// The only test case that rejects this is chess-fault.
#include <bits/stdc++.h>
using namespace std;
typedef vector<string> Grid;

int h, w;
Grid in;

bool wat(const Grid& g, int y, int x) { return y >= 0 && y < h && x >= 0 && x < w && g[y][x] == '.'; }
int nb(const Grid& g, int y, int x) { return wat(g, y - 1, x) + wat(g, y + 1, x) + wat(g, y, x - 1) + wat(g, y, x + 1); }
long long water(const Grid& g) {
	long long c = 0;
	for (auto& s : g) c += count(s.begin(), s.end(), '.');
	return c;
}
// self-check: at least a quarter of the water left?
bool enough(const Grid& g) { return 4 * water(g) >= water(in); }

// a land cell tolerates one more water neighbour only if it has none yet
bool tolerant(const Grid& g, int y, int x) { return y < 0 || y >= h || x < 0 || x >= w || g[y][x] == '.' || nb(g, y, x) == 0; }
mt19937 rng(20241126);
// greedily give back water cells (random order) as long as the map stays valid
void addBack(Grid& g) {
	vector<pair<int, int>> cells;
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.' && g[y][x] == '#') cells.emplace_back(y, x);
	shuffle(cells.begin(), cells.end(), rng);
	for (auto [y, x] : cells)
		if (tolerant(g, y - 1, x) && tolerant(g, y + 1, x) && tolerant(g, y, x - 1) && tolerant(g, y, x + 1)) g[y][x] = '.';
}

// every third row stays water; a single land cell inside such a row would touch water on both
// sides, so ".#." becomes ".##". Best of the three row offsets.
Grid stripes() {
	Grid best;
	long long bc = -1;
	for (int off = 0; off < 3; off++) {
		Grid g(h, string(w, '#'));
		for (int y = off; y < h; y += 3) {
			g[y] = in[y];
			for (int x = 0; x + 2 < w; x++)
				if (g[y][x] == '.' && g[y][x + 1] == '#' && g[y][x + 2] == '.') g[y][x + 2] = '#';
		}
		long long c = water(g);
		if (c > bc) bc = c, best = g;
	}
	return best;
}

// chessboard-optimal lattice {y even, (x + y) % 4 == 0}: best of its 8 translates
Grid lattice() {
	long long c[2][4] = {};
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.') c[y % 2][(x + y) % 4]++;
	int by = 0, bs = 0;
	for (int a = 0; a < 2; a++)
		for (int b = 0; b < 4; b++)
			if (c[a][b] > c[by][bs]) by = a, bs = b;
	Grid g(h, string(w, '#'));
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.' && y % 2 == by && (x + y) % 4 == bs) g[y][x] = '.';
	return g;
}

int main() {
	cin >> h >> w;
	in.assign(h, "");
	for (auto& s : in) cin >> s;
	Grid g = stripes();
	addBack(g);
	if (!enough(g)) {
		g = lattice();
		addBack(g);
	}
	for (auto& s : g) cout << s << '\n';
}
