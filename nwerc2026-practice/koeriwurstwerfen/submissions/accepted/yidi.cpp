#include <bits/stdc++.h>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

int main() {
    cin.tie(0)->sync_with_stdio(0);

    double x;
    cin >> x;
    x = (x-1) * 2 / 9.81;
    cout << setprecision(10) << 2*sqrt(x) << '\n';
}
