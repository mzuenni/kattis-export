#include <algorithm>
#include <iostream>
#include <set>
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

void solve(){
	int n, k;
	cin >> n >> k;
	vector<int> dishes(n);
	for(int &x : dishes) cin >> x;

	multiset<int> remaining(all(dishes));
	int used = 0;
	for(int day = n; day >= 1; day--){
		auto it = remaining.lower_bound(day);
		if(it == remaining.end()){
			it = remaining.lower_bound((day + 1) / 2);
			if(it == remaining.end() || used == k){
				cout << "impossible\n";
				return;
			}
			// Every refrigerated dish reserves a slot from the start.
			used++;
		}
		remaining.erase(it);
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
