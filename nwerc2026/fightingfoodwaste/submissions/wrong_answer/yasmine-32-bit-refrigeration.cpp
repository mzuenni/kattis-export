#include <algorithm>
#include <iostream>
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
	sort(all(dishes));
	vector<int> fridge(n);
	for(int i = 0; i < n; i++){
		if(dishes[i] <= i){
			int missing = (i - dishes[i] + 1) * 2;
			if(missing > i + 1){
				cout << "impossible\n";
				return;
			}
			fridge[i - missing + 1]++;
			if(i < n - 1) fridge[i + 1]--;
		}
	}
	int cur = 0;
	int refrigeration = 0;
	for(int i = 0; i < n; i++){
		cur += fridge[i];
		refrigeration += cur;
		if(refrigeration > 1ll * k * (i + 1)){
			cout << "impossible\n";
			return;
		}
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
