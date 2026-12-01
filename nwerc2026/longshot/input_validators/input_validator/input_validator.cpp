#include "validate.h"
using namespace std;

int main(int argc, char **argv) {
    InputValidator::init(argc, argv);
    using namespace InputValidator;

    Integer n = testIn.integer(1, 19, constraint["n"]);
    testIn.space();
    Integer w = testIn.integer(2, 1'000'000'000 + 1, constraint["w"]);
    testIn.space();
    testIn.integer(1, w / 2 + 1, constraint["d"]); // d
    testIn.newline();

    testIn.integers(1, 1'000'000'000 + 1, constraint["s"], n);
    testIn.newline();

    testIn.eof();
    juryOut << "OK!" << AC;
}
