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
	auto orig = in;

	auto count_water = [&](ll y, ll x){
		ll res = 0;
		if (y > 0 && in[y-1][x] == '.') res++;
		if (x > 0 && in[y][x-1] == '.') res++;
		if (y + 1 < h && in[y+1][x] == '.') res++;
		if (x + 1 < w && in[y][x+1] == '.') res++;
		return res;
	};

	auto ok = [&](ll y, ll x){
		if (y < 0 || y >= h) return true;
		if (x < 0 || x >= w) return true;
		if (in[y][x] == '.') return true;
		return count_water(y, x) <= 1;
	};

	vector<pair<ll, ll>> todo;

	auto add = [&](ll y, ll x, char z = '\0'){
		if (y < 0 || y >= h) return;
		if (x < 0 || x >= w) return;
		if (z != '\0' && in[y][x] != z) return;
		todo.emplace_back(y, x);
	};

	for (ll y = 0; y < h; y++) {
		for (ll x = 0; x < w; x++) {
			add(y, x, '.');
		}
	}
	auto initial = todo.size();

	mt19937_64 rng(123456789);
	for (ll _ = 0; _ < 4; _++) {
		todo.resize(initial);
		shuffle(all(todo), rng);
		for (ll i = 0; i < todo.size(); i++) {
			auto [y, x] = todo[i];
			if (in[y][x] == '.') {
				if (ok(y-1, x) && ok(y, x-1) && ok(y+1, x) && ok(y, x+1)) continue;
				in[y][x] = '#';
				add(y-1, x, '.');
				add(y, x-1, '.');
				add(y+1, x, '.');
				add(y, x+1, '.');
			} else if (orig[y][x] == '.') {
				in[y][x] = '.';
				if (ok(y-1, x) && ok(y, x-1) && ok(y+1, x) && ok(y, x+1)) {
					add(y-1, x, '#');
					add(y, x-1, '#');
					add(y+1, x, '#');
					add(y, x+1, '#');
				} else {
					in[y][x] = '#';
				}
			}
		}
	}

	for (auto& s : in) cout << s << endl;
}
