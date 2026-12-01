#include "validation.h"

using ll = long long;

// Four integers c, d, x, and p.

int main(int argc, char *argv[]) {
    InputValidator v(argc, argv);
    ll c = v.read_integer("c", 0, ll(1e9));
    v.space();
    ll d = v.read_integer("d", 0, ll(1e9));
    v.space();
    ll x = v.read_integer("x", 1, ll(1e9));
    v.space();
    ll p = v.read_integer("p", 1, ll(1e9));
    v.newline();

    if (c > 0) {
        c--;
        d += c / 2;
        c %= 2;
        c++;
    }

    bool has_solution = false;
    for (ll c1 = 0; c1 <= c; c1++) {
        ll d1 = (x - c1*p + 2*p-1) / (2*p);
        ll c2 = c - c1;
        ll d2 = (x - c2*p + 2*p-1) / (2*p);
        has_solution |= d1 + d2 <= d;
    }
    v.check(has_solution, "There must be a solution.");
}
