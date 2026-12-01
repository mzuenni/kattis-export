#include "validation.h"

// One line with three integers n, m, and k.
// m lines, each with one integer s, followed by s integers i.

int main(int argc, char *argv[]) {
    InputValidator v(argc, argv);

    int n = v.read_integer("n", 2, 100000);
    v.space();
    int m = v.read_integer("m", 1, 10000);
    v.space();
    int k = v.read_integer("k", 1, 1000);
    v.newline();

    long long total_s = 0;
    for (int i = 0; i < m; i++) {
        int s = v.read_integer("s", 2, n);
        total_s += s;
        v.space();
        v.read_integers("i", s, 1, n, Unique);
    }
    v.check(total_s <= 500000, "sum of s must be <= 500000");
}
