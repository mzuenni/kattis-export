#include "validate.h"
using namespace OutputValidator;

Integer c = 0;
Integer d = 0;
Integer x = 0;
Integer p = 0;

std::pair<Integer, Integer> parseAndVerify(InputStream& in, std::string_view who, Verdict onError) {
	Integer c1 = in.integer(0, c+1);
	in.space();
	Integer d1 = in.integer(0, d+1);
	in.newline();
	Integer c2 = in.integer(0, c+1);
	in.space();
	Integer d2 = in.integer(0, d+1);
	in.newline();
	in.eof();

	// only check <= ?
	if (c1 + c2 > c) juryOut << who << ": placed " << c1 + c2 << " bombs of type c, but should be at most " << c << onError;
	if (d1 + d2 > d) juryOut << who << ": placed " << d1 + d2 << " bombs of type d, but should be at most " << d << onError;

	if (c1 * p + d1 * 2 * p < x) juryOut << who << ": not enough damage at site 1" << onError;
	if (c2 * p + d2 * 2 * p < x) juryOut << who << ": not enough damage at site 2" << onError;

	Integer p1 = c1 != 0 ? LARGE : d1;
	Integer p2 = c2 != 0 ? LARGE : d2;
	// success probability is increasing in (weakest target, strongest target), compared lexicographically
	return {std::min(p1, p2), std::max(p1, p2)};
}

int main(int argc, char **argv) {
	OutputValidator::init(argc, argv);

	c = testIn.integer();
	d = testIn.integer();
	x = testIn.integer();
	p = testIn.integer();

	auto jury = parseAndVerify(juryAns, "jury", FAIL);
	auto team = parseAndVerify(teamAns, "team", WA);
	if (team > jury) juryOut << "team: has better solution" << FAIL;
	if (jury > team) juryOut << "jury: has better solution" << WA;
	return AC;
}
