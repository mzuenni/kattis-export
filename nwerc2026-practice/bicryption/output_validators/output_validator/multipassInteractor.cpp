#include "validate.h"
using namespace std;

int main(int argc, char **argv) {
	OutputValidator::init(argc, argv);
	Multipass::init();
	using namespace OutputValidator;
	using namespace Multipass;

    if (pass == 0) testIn.expectString("Anna");
    if (pass == 1) testIn.expectString("Ben");
    if (pass > 1) testIn.expectString("Charlotte");
	testIn.newline();

    string sa = juryAns.string();
    string sb = juryAns.string();
    string strategy = juryAns.string();

    string xa, ya, xb, yb;
	if (pass == 0) {
		xa = teamAns.string(regex("[a-z]*"), ssize(sa), ssize(sa)+1);
        teamAns.space();
		ya = teamAns.string(regex("[a-z]*"), ssize(sa), ssize(sa)+1);
        teamAns.newline();
		teamAns.eof();

        for (int i=0; i<ssize(sa); i++) {
            if (xa[i] == ya[i]) {
                juryOut << "WA: Strings x_a and y_a match at position " << i+1 << WA;
            }
            if (xa[i] == sa[i]) {
                juryOut << "WA: Strings x_a and s_a match at position " << i+1 << WA;
            }
            if (ya[i] == sa[i]) {
                juryOut << "WA: Strings y_a and s_a match at position " << i+1 << WA;
            }
        }
		
		nextpass << "Ben" << endl << sb << endl;
		nextstate << xa << ' ' << ya << endl;
		NEXT();
	}
	else if (pass == 1) {
		xb = teamAns.string(regex("[a-z]*"), ssize(sb), ssize(sb)+1);
        teamAns.space();
		yb = teamAns.string(regex("[a-z]*"), ssize(sb), ssize(sb)+1);
        teamAns.newline();
		teamAns.eof();

        for (int i=0; i<ssize(sb); i++) {
            if (xb[i] == yb[i]) {
                juryOut << "WA: Strings x_b and y_b match at position " << i+1 << WA;
            }
            if (xb[i] == sb[i]) {
                juryOut << "WA: Strings x_b and s_b match at position " << i+1 << WA;
            }
            if (yb[i] == sb[i]) {
                juryOut << "WA: Strings y_b and s_b match at position " << i+1 << WA;
            }
        }

		xa = prevstate.string();
		ya = prevstate.string();
    } else {
		xa = prevstate.string();
		ya = prevstate.string();
		xb = prevstate.string();
		yb = prevstate.string();

        string ans = prevstate.string(regex("Anna|Ben"));
        if (ans == "Anna") {
            teamAns.string(regex("[Aa][Nn][Nn][Aa]"));
            teamAns.newline();
            teamAns.expectString(sa);
        } else if (ans == "Ben") {
            teamAns.string(regex("[Bb][Ee][Nn]"));
            teamAns.newline();
            teamAns.expectString(sb);
        } else {
            juryOut << "Name for answer in prevstate is neither Anna nor Ben???" << FAIL;
        }
        cerr << "2" << endl;
        teamAns.newline();
        teamAns.eof();
    }

    if (pass >= 1) {
		nextpass << "Charlotte" << endl;
        nextstate << xa << ' ' << ya << endl << xb << ' ' << yb << endl;

        if (strategy == "fixed") {
            if (pass == 2) juryOut << AC;

            string who = juryAns.string(regex("Anna|Ben"));
            bool swapped = juryAns.integer(0, 2);
            if (swapped) swap(xa, ya), swap(xb, yb); // Not used after so swap is fine
            if (who == "Anna") {
                nextpass << xa << ' ' << ya << endl;
                nextstate << "Anna" << endl;
            } else {
                nextpass << xb << ' ' << yb << endl;
                nextstate << "Ben" << endl;
            }
        } else if (strategy == "all") {
            if (pass == 1) {
                nextpass << xa << ' ' << ya << endl;
                nextstate << "Anna" << endl;
            } else if (pass == 2) {
                nextpass << ya << ' ' << xa << endl;
                nextstate << "Anna" << endl;
            } else if (pass == 3) {
                nextpass << xb << ' ' << yb << endl;
                nextstate << "Ben" << endl;
            } else if (pass == 4) {
                nextpass << yb << ' ' << xb << endl;
                nextstate << "Ben" << endl;
            } else {
                juryOut << AC;
            }
        }
		NEXT();
	}
	judgeAssert(false, "didn't start new pass or give verdict");
}
