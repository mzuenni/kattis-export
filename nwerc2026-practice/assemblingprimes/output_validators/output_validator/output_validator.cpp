#include "validate.h"
#include <sstream>
using namespace OutputValidator;

constexpr Integer MAX_N = 1'000'000'000'000'000'000_int;

bool parseAndVerify(InputStream& in, const std::string& digits, std::string_view who, Verdict onError) {
    std::regex options = caseSensitive.regex("impossible|0|-?[1-9][0-9]*");
    std::string ans = in.string(options);

    bool found = !stringEqual(ans, "impossible");
    if (found) {
        std::istringstream tokenStream(ans);
        InputStream token(tokenStream, false, caseSensitive, juryOut, onError);
        Integer n = token.integer(2, MAX_N + 1);
        if (!isPrime(n)) {
            juryOut << who << " gave a non-prime number!" << onError;
        }
        std::set<char> used_digits_set;
        for (; n > 0; n /= 10) {
            used_digits_set.insert('0' + n%10);
        }
        std::string used_digits(begin(used_digits_set), end(used_digits_set));
        if (!stringEqual(used_digits, digits)) {
            juryOut << who << "'s number uses digits " << used_digits
                << " but should use digits " << digits << "!" << onError;
        }
    }
    in.newline();
    in.eof();
    return found;
}

int main(int argc, char *argv[]) {
    OutputValidator::init(argc, argv);

    std::string digits;
    Integer n = testIn.integer();
    for (Integer i = 0; i < n; i++) {
        digits += testIn.string();
    }

    bool juryFound = parseAndVerify(juryAns, digits, "Jury", FAIL);
    bool teamFound = parseAndVerify(teamAns, digits, "Team", WA);

    if (juryFound == teamFound) {
        teamOut << "OK, jury and team agree." << AC;
    } else if (teamFound) {
        juryOut << "Team found a solution, but jury did not!" << FAIL;
    } else {
        teamOut << "Jury found a solution, but team did not!" << WA;
    }
    return AC;
}
