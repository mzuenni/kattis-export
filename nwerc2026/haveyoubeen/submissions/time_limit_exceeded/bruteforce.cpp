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
	while (true) {
		bool found = false;
		for (ll i = 0; i + 5 <= sz(s); i++) {
			if (s[i+0] == '*' && s[i+1] == '*' && s[i+2] == '*' && s[i+3] == '*' && s[i+4] == '*') continue;
			else if (s[i+0] != 'N' && s[i+0] != '*') continue;
			else if (s[i+1] != 'W' && s[i+1] != '*') continue;
			else if (s[i+2] != 'E' && s[i+2] != '*') continue;
			else if (s[i+3] != 'R' && s[i+3] != '*') continue;
			else if (s[i+4] != 'C' && s[i+4] != '*') continue;
			else {
				res++;
				s[i+0] = s[i+1] = s[i+2] = s[i+3] = s[i+4] = '*';
				found = true;
				break;
			}
		}
		if (!found) break;
	}
	cout << res << endl;
}
