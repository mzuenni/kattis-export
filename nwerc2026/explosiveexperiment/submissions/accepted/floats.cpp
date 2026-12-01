#include <algorithm>
#include <cmath>
#include <iostream>

using namespace std;

#define all(x) begin(x), end(x)
#define sz(x) (ll)(x).size()

using ll = long long;
using ld = long double;

int main(int argc, char **argv) {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	ll a, b;
	ld x, p;
	cin >> a >> b >> x >> p;
	if (a == 0) {
		cout << "0 " << b/2 << " 0 " << b-b/2 << endl;
	} else {
		for (ll ax : {1, 2, 0}) {
			ll b1 = max(0ll, min<ll>(b, ceil((x - ax*p) / (2*p))));
			ll a1 = max(ax, min<ll>(a, ceil((x - b1*2*p) / p)));
			ll a2 = a - a1;
			ll b2 = b - b1;
			if (a1*p+b1*2*p < x || a2*p+b2*2*p < x) continue;
			cout << a1 << " " << b1 << " " << a2 << " " << b2 << endl;
			break;
		}
	}
}
