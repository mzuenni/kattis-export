#include <algorithm>
#include <cmath>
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

void add(int a, int b, int L, vector<int> &t){
	a += L, b += L;
	while(a <= b){
		if(a & 1) t[a++]++;
		if(!(b & 1)) t[b--]++;
		a /= 2, b /= 2;
	}
}

int qry(int a, int L, vector<int> &t){
	a += L;
	int res = 0;
	while(a){
		res += t[a];
		a /= 2;
	}
	return res;
}

void solve(){
	int n, k;
	cin >> n >> k;
	vector<int> dishes(n);
	for(int &x : dishes) cin >> x;
	sort(all(dishes));
	int L = 1<<(int)ceil(log2(n));
	vector<int> t(2*L);
	for(int i = L; i < L+n; i++) t[i] = 2 * dishes[i - L];
	for(int day = 1; day <= n; day++){
		add(day - 1, min(n - 1, day + k - 2), L, t);
		if(qry(day - 1, L, t) < 2 * day){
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
