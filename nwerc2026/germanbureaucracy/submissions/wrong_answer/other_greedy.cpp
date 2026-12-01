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

	vector<pair<ll, ll>> todo;

	for (ll y = 0; y < h; y++) {
		for (ll x = 0; x < w; x++) {
			if (ok(y, x)) continue;
			todo.emplace_back(y, x);
		}
	}

	auto place = [&](ll y1, ll x1, ll y2, ll x2, bool keep = false){
		ll dy = y1 == y2 ? 1 : 0;
		ll dx = x1 == x2 ? 1 : 0;
		vector<pair<ll, ll>> undo;
		auto add = [&](ll y, ll x){
			if (y < 0 || y >= h) return;
			if (x < 0 || x >= w) return;
			if (in[y][x] != '.') return;
			undo.emplace_back(y, x);
			in[y][x] = '#';
		};
		add(y2, x2);
		for (ll m = 0;;) {
			if (ok(y1 + m*dy, x1 + m*dx) && ok(y2 + m*dy, x2 + m*dx)) break;
			m++;
			add(y1 + m*dy, x1 + m*dx);
			add(y2 + m*dy, x2 + m*dx);
		}
		for (ll m = 0;;) {
			if (ok(y1 + m*dy, x1 + m*dx) && ok(y2 + m*dy, x2 + m*dx)) break;
			m--;
			add(y1 + m*dy, x1 + m*dx);
			add(y2 + m*dy, x2 + m*dx);
		}
		if (!keep) {
			for (auto [y, x] : undo) in[y][x] = '.';
		}
		return undo.size();
	};

	mt19937_64 rng(123456789);
	shuffle(all(todo), rng);
	for (auto [y, x] : todo) {
		if (ok(y, x)) continue;
		ll a = place(y, x, y - 1, x);
		ll b = place(y, x, y, x - 1);
		ll c = place(y, x, y + 1, x);
		ll d = place(y, x, y, x + 1);
		ll mi = min({a, b, c, d});
		if (a == mi) place(y, x, y - 1, x, true);
		else if (b == mi) place(y, x, y, x - 1, true);
		else if (c == mi) place(y, x, y + 1, x, true);
		else if (d == mi) place(y, x, y, x + 1, true);
	}

	for (auto& s : in) cout << s << endl;
}
