#include <algorithm>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

//#define int long long

using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
#define pb push_back
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;

double isect(pii a, pii b){
	if(a.first == b.first) return 0;
	return (b.second - a.second) / (double)(a.first - b.first);
}

signed main(){
	cin.tie(0);
	ios::sync_with_stdio(0);
	int n;
	cin >> n;
	vector<pii> cars(n);
	for(auto &[v, x] : cars) cin >> x >> v;
	sort(all(cars));
	double sol = 0;
	for(int i = 1; i < n; i++){
		sol = max(sol, isect(cars[i-1], cars[i]));
	}
	cout << setprecision(6) << fixed << sol << "\n";
}
