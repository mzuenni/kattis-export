#include <iostream>
#include <vector>

using namespace std;
using ll = long long;

int main() {
    ll c, d, x, p;
    cin >> c >> d >> x >> p;

    for (ll i = c - 1; i >= -1; --i) {
        // Iterate from c-1 down to 1, then c, then 0
        ll c1 = i == 0 ? c : i == -1 ? 0 : i;
        for (ll offset : {0, -1}) {
            ll num = x - c1 * p + 2 * p + offset;
            ll den = 2 * p;
            ll d1 = num >= 0 ? num / den : (num - den + 1) / den;
            ll c2 = c - c1;
            ll d2 = d - d1;
            if (c == 0) {
                d1 = d / 2;
                d2 = (d + 1) / 2;
            }
            if (d1 >= 0 && c2 >= 0 && d2 >= 0 && c2 * p + d2 * 2 * p >= x) {
                cout << c1 << " " << d1 << endl;
                cout << c2 << " " << d2 << endl;
                return 0;
            }
        }
    }
    return 0;
}
