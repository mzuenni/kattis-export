#include <iostream>
#include <vector>
#include <algorithm>

using ll = long long;
using namespace std;

bool prime_naive(ll n) {
	for (ll d = 2; d * d <= n; ++d) {
		if (n % d == 0) return false;
	}
	return true;
}

vector<ll> smallPrimes;

void fillSmallPrimes() {
	for (ll n = 2; n <= 1000000; ++n) {
		if (prime_naive(n)) smallPrimes.push_back(n);
	}
}

bool prime(ll n) {
	for (const auto &d : smallPrimes) {
		if (n % d == 0) return false;
		if (d * d > n) return true;
	}
	return true;
}

ll con(const string &s) {
	ll ans = 0;
	for (const auto &c : s) {
		ans = 10 * ans + (ll)(c - '0');
	}
	return ans;
}

// test case: 234
// 

int main() {
	fillSmallPrimes();

	int n;
	cin >> n;
	string s(n, '0');
	for (auto &c : s) cin >> c;

	if (s == "2" || s == "3" || s == "5" || s == "7") {
		cout << s << "\n";
		return 0;
	}
	if (s == "1") {
		cout << "11\n";
		return 0;
	}
	if (size(s) == 1) {
		cout << "impossible\n";
		return 0;
	}

	reverse(begin(s), end(s));
	ll st = 0;

	vector<ll> t;
	
	for (const char &c : s) {
		ll d = (ll)(c - '0');
		st = 10 * st + d;
		t.push_back(d);
	}
	while (size(s) + size(t) < 11) {
		t.insert(end(t), begin(t), end(t));
	}

	for (int i = 0; i < 1000; ++i) {
		ll xx = con(s);
		ll len = 12 - (i % 3);
		for (int i = 0; i < len - size(s); ++i) {
			xx = 10 * xx + t[i + (size(t) - (len - size(s)))];
		}
		if (prime(xx)) {
			cout << xx << "\n";
			return 0;
		}
		prev_permutation(begin(s), end(s));
		next_permutation(begin(t), end(t));
	}
	cout << "impossible\n";
	return 0;
}
