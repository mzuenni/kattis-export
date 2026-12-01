// Horizontal domino mask moved right by 0 to 3 columns and vertical domino mask with the shifts
// dy, dx in {0, 1}. The best of the eight masks is printed.
// Wrong: the eight masks cover every cell (so a single water cell is fine), but no four of them
// are disjoint. With water on the cells (0,1), (1,0), (1,1), (1,2), (1,3) of a 4x4 block every
// mask keeps at most one of the five.
// The only test case that rejects this is manual11.
#include <bits/stdc++.h>
using namespace std;

int h, w;
vector<string> in, best;
long long bestKept = -1;

void attempt(const vector<string>& p, int dy, int dx) {
	vector<string> out = in;
	long long kept = 0;
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++) {
			if (p[(y + dy) % 4][(x + dx) % 4] != '.') out[y][x] = '#';
			kept += out[y][x] == '.';
		}
	if (kept > bestKept) bestKept = kept, best = out;
}

int main() {
	cin >> h >> w;
	in.resize(h);
	for (auto& s : in) cin >> s;
	for (int dx = 0; dx < 4; dx++)
		attempt({"##..", "####", "..##", "####"}, 0, dx);
	for (int dy = 0; dy < 2; dy++)
		for (int dx = 0; dx < 2; dx++)
			attempt({".###", ".###", "##.#", "##.#"}, dy, dx);
	for (auto& s : best) cout << s << '\n';
}
