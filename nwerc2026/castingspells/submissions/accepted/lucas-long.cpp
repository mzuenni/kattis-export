#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <numeric>

#define all(x) (x).begin(), (x).end()
using ll = long long;
using namespace std;
constexpr int B = 9;

ll f[1<<B][1<<B], g[1<<B][1<<B], cntH[1<<B];

int high(int x){
	return x >> B;
}
int low(int x){
	return x & ((1<<B)-1);
}

int main(){
	for(int x = 0; x < (1<<B); x++){
		for(int y = 0; y < (1<<B); y++){
			int c = 0;
			for(int i = B-1; i >= 0; i--){
				if(!(1 & (x >> i)) && (1 & (y >> i))) f[x][y] = f[x][y]*2 + 1;
				else if((1 & (x >> i)) && !(1 & (y >> i))) f[x][y] *= 2;
				else c++;
			}
			f[x][y] <<= c;
			g[x][y] = 1 << c;
		}
	}
	int n, s;
	cin >> n >> s;
	map<string, int> mp;
	string name;
	for(int i = 0; i < s; i++){
		cin >> name;
		mp[name] = s-1-i;
	}
	vector<int> a(n);
	for(int i = 0, k; i < n; i++){
		cin >> k;
		for(int j = 0; j < k; j++){
			cin >> name;
			a[i] |= 1 << mp[name];
		}
		cntH[high(a[i])]++;
	}
	vector<int> ord(n);
	iota(all(ord), 0);
	sort(all(ord), [&](int i, int j){return pair(high(a[i]), i) < pair(high(a[j]), j);});
	vector<ll> acc(1<<B, 0), accLt(1<<B, 0), ans(n);
	for(int oi = 0, j = 0; oi < n; oi++){
		int i = ord[oi];
		if(oi == 0 || high(a[ord[oi]]) != high(a[ord[oi-1]])){
			j = 0;
			acc.assign(1<<B, 0);
			accLt.assign(1<<B, 0);
			for(int k = 0; k < n; k++) acc[low(a[k])] += g[high(a[i])][high(a[k])];	
		}
		for(; j<i; j++) accLt[low(a[j])] += g[high(a[i])][high(a[j])];
		for(int msk = 0; msk < (1<<B); msk++){
			ans[i] += cntH[msk] * f[high(a[i])][msk] << B;
			ans[i] += acc[msk] * f[low(a[i])][msk] + accLt[msk] * g[low(a[i])][msk];
		}
	}
	for(int i = 0; i < n; i++){
		cout << setprecision(14) << 1.0 + (double)ans[i] / (1ll << (2*B)) << " \n"[i==n-1];
	}
}
