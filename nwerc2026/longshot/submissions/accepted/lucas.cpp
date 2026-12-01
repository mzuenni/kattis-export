#include <iostream>
#include <algorithm>
#include <vector>
#include <iomanip>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)size(x)
using ll = long long;

int main(){
	int n;
	ll d, w;
	cin >> n >> w >> d;
	vector<ll> s(n);
	for(ll &e : s) cin >> e;
	ll sum = 0;
	for(ll x : s) sum += x;
	auto check = [&](double x){
		vector<pair<int, ll>> dp(1<<n);
		for(int msk = 0; msk < (1<<n); msk++){
			for(int i = 0; i < n; i++){
				if(1 & (msk >> i)){
					auto val = dp[msk ^ (1<<i)];
					val.second += s[i];
					if(val.second >= 2*d-x){
						val.first++;
						val.second = 0;
					}
					dp[msk] = max(dp[msk], val);
				}
			}
		}
		return x*(dp[(1<<n)-1].first+1) >= w - sum;
	};
	double lo = 0, hi = w;
	for(int it = 0; it < 60; it++){
		double mi = (lo + hi) / 2;
		if(check(mi)) hi = mi;
		else lo = mi;
	}
	cout << setprecision(10) << max(0.0, 1.0 - double(lo)/double(2*d)) << "\n";
}
