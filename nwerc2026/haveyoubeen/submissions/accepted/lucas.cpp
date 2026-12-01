#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)size(x)
using ll = long long;

string t = "NWERC#";

int main(){
	string s;
	cin >> s;
	int j = 0, ans = 1;
	for(int i = 0; i < sz(s); i++){
		if(s[i] == t[j]) j++;
		else j = find(all(t), s[i])-t.begin()+1, ans++;
	}
	cout << ans << "\n";
}
