// Two heuristics with a check in between: (1) 2x2 squares of water in a 4x4 raster (best of the 4
// offsets). That is invalid where a square is only partly water, so the map is repaired greedily
// and water is put back greedily in random order. (2) If that keeps less than 25%: keep the cells
// with y even and (x + y) % 4 == 0, which is optimal on a chessboard (best of the 8 translates).
// Wrong: neither part has a guarantee.
// The only test case that rejects this is manual10.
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

// make the map valid: every land cell with more than one water neighbour keeps the first one
// (up, left, right, down) and fills the others; repeat until nothing changes
void repair(Grid& g) {
	const int dy[4] = {-1, 0, 0, 1}, dx[4] = {0, -1, 1, 0};
	for (bool changed = true; changed;) {
		changed = false;
		for (int y = 0; y < h; y++)
			for (int x = 0; x < w; x++) {
				if (g[y][x] != '#' || nb(g, y, x) <= 1) continue;
				bool first = true;
				for (int d = 0; d < 4; d++)
					if (wat(g, y + dy[d], x + dx[d])) {
						if (!first) g[y + dy[d]][x + dx[d]] = '#';
						first = false;
					}
				changed = true;
			}
	}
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

Grid squares() {
	long long c[2][2] = {};
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.') c[y / 2 % 2][x / 2 % 2]++;
	int by = 0, bx = 0;
	for (int a = 0; a < 2; a++)
		for (int b = 0; b < 2; b++)
			if (c[a][b] > c[by][bx]) by = a, bx = b;
	Grid g(h, string(w, '#'));
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.' && y / 2 % 2 == by && x / 2 % 2 == bx) g[y][x] = '.';
	return g;
}

int main() {
	cin >> h >> w;
	in.assign(h, "");
	for (auto& s : in) cin >> s;
	Grid g = squares();
	repair(g);
	addBack(g);
	if (!enough(g)) g = lattice();
	for (auto& s : g) cout << s << '\n';
}
