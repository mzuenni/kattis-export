#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <numeric>
using namespace std;

int main(){
	int n, s;
	cin >> n >> s;
	map<string, int> mp;
	for(int i = 0; i < s; i++){
		string name;
		cin >> name;
		mp[name] = s-1-i;
	}
	vector<int> a(n);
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
		double ans = 1;
		for(int j = 0; j < n; j++){
			double res = (j < i);
			for(int k = 0; k < s; k++){
				if((1 & (a[i] >> k)) && !(1 & (a[j] >> k))) res = res / 2;
				if(!(1 & (a[i] >> k)) && (1 & (a[j] >> k))) res = (res + 1) / 2;
			}
			ans += res;
		}
		cout << setprecision(12) << ans << " ";
	}
	cout << "\n";
}
