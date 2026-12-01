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

	// [tie, y, x]
	using entry = array<ll, 3>;
	priority_queue<entry> todo;
	mt19937_64 rng(123456789);
	uniform_int_distribution<ll> dist;

	auto add = [&](ll y, ll x){
		if (y < 0 || y >= h) return;
		if (x < 0 || x >= w) return;
		if (in[y][x] != '.') return;
		todo.emplace(entry{dist(rng), y, x});
	};

	for (ll y = 0; y < h; y++) {
		for (ll x = 0; x < w; x++) {
			add(y, x);
		}
	}
	/*for (ll y = 0; y < h; y++) {
		for (ll x = 0; x < w; x++) {
			cout << ok(y, x);
		}
		cout << endl;
	}*/

	while (!todo.empty()) {
		auto [_, y, x] = todo.top();
		todo.pop();
		if (in[y][x] != '.') continue;
		if (ok(y-1, x) && ok(y, x-1) && ok(y+1, x) && ok(y, x+1)) continue;
		in[y][x] = '#';
		add(y-1, x);
		add(y, x-1);
		add(y+1, x);
		add(y, x+1);
	}

	for (auto& s : in) cout << s << endl;
}
