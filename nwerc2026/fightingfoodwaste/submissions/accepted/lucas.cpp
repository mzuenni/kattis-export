#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
#define all(x) (x).begin(), (x).end()
using ll = long long;

int main(){
	int n, k;
	cin >> n >> k;
	vector<int> a(n);
	for(int &e : a) cin >> e;
	sort(all(a));
	vector<ll> b(n+1);
	for(int i = 0; i < n; i++){
		int need = max(0, 2*(i+1-a[i]));
		if(need > i+1){
			cout << "impossible\n";
			return 0;
		}
		b[i-need+1]++;
		b[i+1]--;
	}
	for(int i = 0; i < n; i++) b[i+1] += b[i];
	for(int i = 0; i < n; i++) b[i+1] += b[i];
	for(int i = 0; i < n; i++){
		if(b[i] > k*ll(i+1)){
			cout << "impossible\n";
			return 0;
		}
	}
	cout << "possible\n";
}
