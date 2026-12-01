#include <iostream>
using namespace std;

const int oo = 2e9;

int main() {
    int c, d, x, p;
    cin >> c >> d >> x >> p;
    x = (x+p-1) / p;
    int best = -1, bc1 = 0, bd1 = 0;
    for (int c1 = 0; c1 <= c; c1++) {
        int c2 = c-c1;
        for (int d1 = 0; d1 <= d; d1++) {
            int d2 = d-d1;
            if (2*d1 < x-c1 || 2*d2 < x-c2) continue;
            int f1 = c1 ? oo : d1, f2 = c2 ? oo : d2;
            int cur = f1 < f2 ? f1 : f2;
            if (cur > best) {
                best = cur, bc1 = c1, bd1 = d1;
            }
        }
    }
    int bc2 = c-bc1, bd2 = d-bd1;
    cout << bc1 << ' ' << bd1 << '\n';
    cout << bc2 << ' ' << bd2 << '\n';
}
