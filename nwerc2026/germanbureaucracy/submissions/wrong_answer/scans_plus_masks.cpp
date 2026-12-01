// Best of 12 attempts: greedy insertion in reading order on all 8 symmetries of the grid, and
// the domino mask ..##/####/##../#### with two row shifts, horizontally and vertically, each
// followed by greedy insertion of whatever still fits.
// Wrong: only 4 of the 16 translates of the mask are tried and the greedy runs have no guarantee.
// The only test case that rejects this is chess-holes.
#include <bits/stdc++.h>
using namespace std;
typedef vector<string> Grid;

long long water(const Grid& g) {
	long long c = 0;
	for (auto& s : g) c += count(s.begin(), s.end(), '.');
	return c;
}
// the 8 symmetries of the grid: k&1 mirror rows, k&2 mirror columns, k&4 transpose
Grid sym(Grid g, int k) {
	if (k & 1) reverse(g.begin(), g.end());
	if (k & 2) for (auto& s : g) reverse(s.begin(), s.end());
	if (k & 4) {
		Grid t(g[0].size(), string(g.size(), '#'));
		for (size_t y = 0; y < g.size(); y++)
			for (size_t x = 0; x < g[0].size(); x++) t[x][y] = g[y][x];
		g = t;
	}
	return g;
}
Grid unsym(Grid g, int k) {
	if (k & 4) g = sym(g, 4);
	return sym(g, k & 3);
}
bool wat(const Grid& g, int y, int x) { return y >= 0 && y < (int)g.size() && x >= 0 && x < (int)g[0].size() && g[y][x] == '.'; }
int nb(const Grid& g, int y, int x) { return wat(g, y - 1, x) + wat(g, y + 1, x) + wat(g, y, x - 1) + wat(g, y, x + 1); }
bool tolerant(const Grid& g, int y, int x) { return y < 0 || y >= (int)g.size() || x < 0 || x >= (int)g[0].size() || g[y][x] == '.' || nb(g, y, x) == 0; }

// greedy insertion in reading order, starting from g: add a water cell whenever all its land
// neighbours can take one more water neighbour
Grid insertion(const Grid& in, Grid g) {
	int h = in.size(), w = in[0].size();
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.' && g[y][x] == '#' && tolerant(g, y - 1, x) && tolerant(g, y + 1, x) && tolerant(g, y, x - 1) && tolerant(g, y, x + 1))
				g[y][x] = '.';
	return g;
}

int main() {
	int h, w;
	cin >> h >> w;
	Grid in(h);
	for (auto& s : in) cin >> s;
	Grid best;
	long long bc = -1;
	auto take = [&](const Grid& g) {
		long long c = water(g);
		if (c > bc) bc = c, best = g;
	};
	const string brick[4] = {"..##", "####", "##..", "####"};
	for (int k = 0; k < 8; k++) {
		Grid s = sym(in, k);
		take(unsym(insertion(s, Grid(s.size(), string(s[0].size(), '#'))), k));
	}
	for (int k = 0; k < 8; k += 4) // k = 0: horizontal dominoes, k = 4: vertical dominoes
		for (int dy = 0; dy < 2; dy++) {
			Grid s = sym(in, k), g(s.size(), string(s[0].size(), '#'));
			for (size_t y = 0; y < s.size(); y++)
				for (size_t x = 0; x < s[0].size(); x++)
					if (s[y][x] == '.' && brick[(y + dy) % 4][x % 4] == '.') g[y][x] = '.';
			take(unsym(insertion(s, g), k));
		}
	for (auto& s : best) cout << s << '\n';
}
