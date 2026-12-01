// A horizontal and a vertical domino mask, each with the shifts dy, dx in {0, 1}. The first mask
// that keeps 25% is printed.
// Wrong: the disjoint shifts are {0,1} x {0,2} for the horizontal mask and {0,2} x {0,1} for the
// vertical one. These eight masks never keep a cell with (row, column) mod 4 in {(0,2), (2,0)}.
// The only test case that rejects this is manual6.
#include <bits/stdc++.h>
using namespace std;

int main() {
	int h, w;
	cin >> h >> w;
	vector<string> in(h);
	for (auto& s : in) cin >> s;
	long long water = 0;
	for (auto& s : in) water += count(s.begin(), s.end(), '.');

	vector<string> last;
	auto solve = [&](const vector<string>& pattern) {
		for (int dy : {0, 1})
			for (int dx : {0, 1}) {
				vector<string> out = in;
				long long remain = 0;
				for (int y = 0; y < h; y++)
					for (int x = 0; x < w; x++) {
						if (pattern[(y + dy) % 4][(x + dx) % 4] != '.') out[y][x] = '#';
						remain += out[y][x] == '.';
					}
				last = out;
				if (4 * remain >= water) {
					for (auto& s : out) cout << s << '\n';
					exit(0);
				}
			}
	};
	solve({"..##", "####", "##..", "####"});
	solve({".###", ".###", "##.#", "##.#"});
	for (auto& s : last) cout << s << '\n'; // cannot happen (?)
}
