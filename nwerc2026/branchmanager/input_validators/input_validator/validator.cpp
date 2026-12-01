#include "validate.h"

constexpr Integer MAX_N = 600;
constexpr Integer MAX_K = 600;

int main(int argc, char *argv[]) {
    InputValidator::init(argc, argv);
    using namespace InputValidator;

    Integer n = testIn.integer(2, MAX_N + 1, constraint["n"]);
    testIn.space();
    testIn.integer(1, MAX_K + 1, constraint["k"]);
    testIn.newline();

    auto p = testIn.integers(n-1, 1, n, constraint["p"]);
    testIn.newline();

    for (int i=2; i<=n; i++) {
        if (p[i-2] >= i) juryOut << "Parent must have smaller number." << WA;
    }

    testIn.eof();

    return AC;
}
