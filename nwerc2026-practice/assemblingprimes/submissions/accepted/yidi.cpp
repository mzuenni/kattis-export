#include <iostream>
#include <bitset>
#include <string>
#include <vector>
#include <cassert>
#include <random>
#include <algorithm>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

mt19937 rng(42);
int main() {
    cin.tie(0)->sync_with_stdio(0);

    constexpr int N = 1e6;
    bitset<N> ps;
    vector<int> p;
    for (int i=2; i<N; i++) if (!ps[i]) {
        p.push_back(i);
        for (int j=i; j<N; j+=i) ps[i] = true;
    }

    int n;
    cin >> n;
    string s(n, '0');
    for (auto &c : s) cin >> c;
    constexpr int B = 1e4;
    for (int i=B * (s == "0"); i<B; i++) {
        while (s[0] == '0') {
            shuffle(all(s), rng);
        }
        string t = s;
        int len = rng() % 11 + 1;
        while (ssize(t) < len) {
            t += s[rng() % ssize(s)];
        }

        ll x = stoll(t);
        if (x == 1) continue;
        bool prime = true;
        for (int e : p) {
            if ((ll)e*e > x) break;
            if (x % e == 0) {
                prime = false;
                break;
            }
        }
        if (prime) {
            cout << t << '\n';
            goto SKIP;
        }
    }
    cout << "impossible\n";
    SKIP:;
}
