// Horizontal domino mask ##../####/..##/#### with the shifts dy in {0, 1, 2} and dx in {0, 1}.
// The best of the six masks is printed.
// Wrong: six masks that keep a quarter of the grid each look like more than enough, but four
// disjoint ones need dx in {0, 2}. Cells with (row, column) mod 4 in {(1,2), (3,0)} are in none.
// The only test case that rejects this is manual8 (a single water cell).
#include <bits/stdc++.h>
using namespace std;

int main() {
	int h, w;
	cin >> h >> w;
	vector<string> g(h);
	for (auto& s : g) cin >> s;
	const string P[4] = {"##..", "####", "..##", "####"};
	long long best = -1;
	int by = 0, bx = 0;
	for (int dy = 0; dy < 3; dy++)
		for (int dx = 0; dx < 2; dx++) {
			long long cnt = 0;
			for (int y = 0; y < h; y++)
				for (int x = 0; x < w; x++)
					if (g[y][x] == '.' && P[(y + dy) % 4][(x + dx) % 4] == '.') cnt++;
			if (cnt > best) best = cnt, by = dy, bx = dx;
		}
	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++)
			if (P[(y + by) % 4][(x + bx) % 4] != '.') g[y][x] = '#';
		cout << g[y] << '\n';
	}
}
