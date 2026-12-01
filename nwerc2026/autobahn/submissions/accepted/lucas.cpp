#include <iostream>
#include <algorithm>
#include <vector>
#include <iomanip>
using namespace std;
#define all(x) (x).begin(), (x).end()

int main(){
	int n;
	cin >> n;
	vector<int> x(n), v(n);
	for(int i = 0; i < n; i++) cin >> x[i] >> v[i];
	vector<int> ord(n);
	for(int i = 0; i < n; i++) ord[i] = i;
	sort(all(ord), [&](int i, int j){return pair(v[i], x[i]) < pair(v[j], x[j]);});
	auto check = [&](double t){
		double last = 0;
		for(int i : ord){
			double pos = x[i] + t*v[i];
			if(pos < last) return false;
			last = pos;
		}
		return true;
	};
	double lo = 0, hi = 1e9;
	for(int it = 0; it < 50; it++){
		double mid = (lo + hi) / 2;
		if(check(mid)) hi = mid;
		else lo = mid;
	}
	cout << setprecision(10) << lo << "\n";
}
