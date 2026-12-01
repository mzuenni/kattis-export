#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
#define all(x) (x).begin(), (x).end()

int main(){
	int n;
	cin >> n;
	vector<int> p(n), q(n);
	for(int &e : p) cin >> e, e--;
	for(int &e : q) cin >> e, e--;
	vector<int> pinv(n);
	for(int i = 0; i < n; i++) pinv[p[i]] = i;
	vector<int> cnt(n);
	for(int i = 0; i < n; i++){
		cnt[(i-pinv[q[i]]+n)%n]++;
	}
	cout << n - *max_element(all(cnt)) << "\n";
}
