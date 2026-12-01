// On a chessboard the best one can do is to keep the cells with y even and (x + y) % 4 == 0.
// This takes the best of the 8 translates of that lattice and then puts water back greedily in
// reading order whenever the map stays valid.
// Wrong: the lattice only contains an eighth of the cells and the greedy step has no guarantee.
// The only test case that rejects this is manual12.
#include <bits/stdc++.h>
using namespace std;

int main() {
	int h, w;
	cin >> h >> w;
	vector<string> in(h);
	for (auto& s : in) cin >> s;
	long long c[2][4] = {};
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.') c[y % 2][(x + y) % 4]++;
	int by = 0, bs = 0;
	for (int a = 0; a < 2; a++)
		for (int b = 0; b < 4; b++)
			if (c[a][b] > c[by][bs]) by = a, bs = b;
	vector<string> out(h, string(w, '#'));
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.' && y % 2 == by && (x + y) % 4 == bs) out[y][x] = '.';
	auto water = [&](int y, int x) { return y >= 0 && y < h && x >= 0 && x < w && out[y][x] == '.'; };
	auto cnt = [&](int y, int x) { return water(y - 1, x) + water(y + 1, x) + water(y, x - 1) + water(y, x + 1); };
	auto free_ = [&](int y, int x) { return y < 0 || y >= h || x < 0 || x >= w || out[y][x] == '.' || cnt(y, x) == 0; };
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
			if (in[y][x] == '.' && out[y][x] == '#' && free_(y - 1, x) && free_(y + 1, x) && free_(y, x - 1) && free_(y, x + 1))
				out[y][x] = '.';
	for (auto& s : out) cout << s << '\n';
}
