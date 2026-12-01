#include <algorithm>
#include <iostream>
#include <vector>

#define int long long

using namespace std;

#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) (int)(x).size()
#define pb push_back
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;

void solve(){
	int n, k;
	cin >> n >> k;
	vector<int> dishes(n);
	for(int &x : dishes) cin >> x;
	sort(all(dishes));

	int budget = k;
	for(int day = 1; day <= n; day++, budget += k){
		if(dishes[day - 1] >= day) continue;
		if(budget < (day - dishes[day - 1]) * 2 || (day - dishes[day - 1]) * 2 > day){
			cout << "impossible\n";
			return;
		}
		budget -= (day - dishes[day - 1]) * 2;
	}
	cout << "possible\n";
}

signed main(){
	cin.tie(0);
	ios::sync_with_stdio(0);
	int t = 1;
	//cin >> t;
	while(t--) solve();
}
