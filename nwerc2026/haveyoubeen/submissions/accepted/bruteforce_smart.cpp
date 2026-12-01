#include <iostream>
#include <string>
#include <cassert>
using namespace std;

#define all(x) begin(x), end(x)
#define sz(x) (ll)(x).size()

using ll = long long;
using ld = long double;

int main(int argc, char **argv) {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	string s;
	cin >> s;
	ll res = 0;
	for (ll i = 0; i + 5 <= sz(s);) {
		if (s[i+0] == '*' && s[i+1] == '*' && s[i+2] == '*' && s[i+3] == '*' && s[i+4] == '*') i++;
		else if (s[i+0] != 'N' && s[i+0] != '*') i++;
		else if (s[i+1] != 'W' && s[i+1] != '*') i++;
		else if (s[i+2] != 'E' && s[i+2] != '*') i++;
		else if (s[i+3] != 'R' && s[i+3] != '*') i++;
		else if (s[i+4] != 'C' && s[i+4] != '*') i++;
		else {
			res++;
			s[i+0] = s[i+1] = s[i+2] = s[i+3] = s[i+4] = '*';
			i = max(0ll, i - 4);
		}
	}
	cout << res << endl;
}
