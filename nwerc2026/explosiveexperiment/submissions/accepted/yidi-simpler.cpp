#include <algorithm>
#include <iostream>

using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

int main() {
    cin.tie(0)->sync_with_stdio(0);

    ll a, b, x, p;
    cin >> a >> b >> x >> p;
    x = (x + p - 1) / p;

    ll a1, b1;
    if (a == 0) {
        a1 = 0;
        b1 = b / 2;
    } else {
        a1 = 1;
        b1 = min(x / 2, b);
        if (a1 + 2*b1 < x) {
            a1 = x - 2*b1;
        } else if ((a - a1) + 2 * (b - b1) < x) {
            a1++, b1--;
        }
    }
    cout << a1 << ' ' << b1 << '\n' << a-a1 << ' ' << b-b1 << '\n';
}
