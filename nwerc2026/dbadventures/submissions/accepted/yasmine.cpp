#include <cstring>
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

signed main(){
	cin.tie(0);
	ios::sync_with_stdio(0);
	int n;
	cin >> n;
	vector<int> p(n), q(n);
	for(int &x : q){
		cin >> x;
		x--;
	}
	for(int i = 0; i < n; i++) p[q[i]] = i;
	memset(&q[0], 0, 4*n);
	int sol = 0;
	for(int i = 0; i < n; i++){
		int x;
		cin >> x;
		x--;
		int eq = p[x] - i;
		if(eq < 0) eq += n;
		q[eq]++;
		sol = max(sol, q[eq]);
	}
	cout << n - sol << "\n";
}
