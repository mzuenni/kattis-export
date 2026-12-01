#include <bits/stdc++.h>
using namespace std;

#define all(x) begin(x), end(x)
#define sz(x) (ll)(x).size()

using ll = long long;
using ld = long double;

int main(int argc, char **argv) {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	ll h, w;
	cin >> h >> w;
	vector<string> in(h);
	for (auto& s : in) cin >> s;

	auto solve = [&](const vector<string>& pattern){
		for (ll dy : {0, 1, 2, 3, 4, 5}) {
			for (ll dx : {0, 1, 2, 3, 4, 5}) {
				ll water = 0;
				ll remain = 0;
				for (ll y = 0; y < h; y++) {
					for (ll x = 0; x < w; x++) {
						water += in[y][x] == '.';
						remain += in[y][x] == '.' && pattern[(y+dy)%sz(pattern)][(x+dx)%sz(pattern[0])] == '.';
					}
				}
				if (remain >= (water + 3) / 4) {
					for (ll y = 0; y < h; y++) {
						for (ll x = 0; x < w; x++) {
							if (pattern[(y+dy)%sz(pattern)][(x+dx)%sz(pattern[0])] != '.') in[y][x] = '#';
						}
						cout << in[y] << endl;
					}
					exit(0);
				}
			}
		}
	};

	solve({
		".####.",
		"##.###",
		"####.#",
		"#.####",
		"###.##",
	});
	solve({
		".####",
		"###.#",
		"#.###",
		"####.",
		"##.##",
		".####",
	});
	return 1;
}
