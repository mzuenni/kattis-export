#include "validate.h"
using namespace InputValidator;

constexpr std::string_view NWERC = "NWERC";

int main(int argc, char **argv) {
    InputValidator::init(argc, argv);

    std::string s = testIn.string(NWERC.size(), 200'001, constraint["s"]);
    testIn.newline();
    testIn.eof();

    std::string t(s.size(), '*');
    for (Integer i = s.size() - NWERC.size(); i >= 0; i--) {
        for (Integer j = 0; j < NWERC.size(); j++) {
            if (s[i + j] == NWERC[j])
                t.replace(i, NWERC.size(), NWERC);
        }
    }
    for (Integer i = 0; i + NWERC.size() <= s.size(); i++) {
        if (s[i] == NWERC[0])
            t.replace(i, NWERC.size(), NWERC);
    }

    if (t.find('*') != std::string::npos)
        juryOut << "invalid string " << t << WA;
    if (s != t)
        juryOut << "invalid string " << t << WA;
    juryOut << "ok" << AC;
}
