#include <iostream>
#include <algorithm>
#include <vector>
#include <random>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)size(x)

using ll = long long;
constexpr int LEN = 12;

mt19937 rng(42);

bool check(vector<int> a){
	if(a[0] == 0) return false;
	ll x = a[0];
	for(int i = 1; i < sz(a); i++){
		x = 10*x + a[i];
	}
	if(x == 1) return false;
	for(ll d = 2; d*d <= x; d++){
		if(x % d == 0) return false;
	}
	return true;
}

int main(){
	int n;
	cin >> n;
	vector<int> s(n);
	for(int &e : s) cin >> e;
	for(int it = 0; it < 10000; it++){
		vector<int> a = s;
		shuffle(all(a), rng);
		int len = uniform_int_distribution<int>(sz(a), LEN)(rng);
		while(sz(a) < len){
			int i = uniform_int_distribution<int>(0, sz(a))(rng);
			int d = uniform_int_distribution<int>(0, sz(s)-1)(rng);
			a.insert(a.begin()+i, s[d]);
		}
		if(check(a)){
			for(int d : a) cout << d;
			cout << "\n";
			return 0;
		}
	}
	cout << "impossible\n";
}
