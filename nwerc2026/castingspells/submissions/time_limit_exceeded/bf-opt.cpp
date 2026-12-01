#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <numeric>
using namespace std;
using ll = long long;

#pragma GCC optimize("unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <immintrin.h>


int main(){
	cin.tie(0)->sync_with_stdio(false);
	int n, s;
	cin >> n >> s;
	map<string, int> mp;
	for(int i = 0; i < s; i++){
		string name;
		cin >> name;
		mp[name] = s-1-i;
	}
	vector<uint> a(n);
	for(int i = 0; i < n; i++){
		int k;
		cin >> k;
		for(int j = 0; j < k; j++){
			string name;
			cin >> name;
			a[i] |= 1 << mp[name];
		}
	}
	for(int i = 0; i < n; i++){
		ll ans = 0;
		for(int j = 0; j < i; j++){
			uint x = a[i]^a[j];
			uint p = popcount(x);
			uint y = _pext_u32(a[j], x);
			ans += (y + 1) << (s - p);
		}
		for(int j = i+1; j < n; j++){
			uint x = a[i]^a[j];
			uint p = popcount(x);
			uint y = _pext_u32(a[j], x);
			ans += y << (s - p);
		}
		cout << setprecision(12) << 1.0 + (double)ans/(1<<s) << " ";
	}
	cout << "\n";
}
