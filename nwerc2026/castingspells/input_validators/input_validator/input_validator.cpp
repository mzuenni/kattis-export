#include "validate.h"
#include <set>
#include <string>
#include <regex>

constexpr Integer MIN_S = 1;
constexpr Integer MAX_S = 18;
constexpr Integer MIN_N = 1;
constexpr Integer MAX_N = 150'000;
constexpr Integer MAX_LEN = 20;
constexpr Integer TOTAL_LEN = 3'000'000;

int main(int argc, char *argv[]) {
	InputValidator::init(argc, argv);
	using namespace InputValidator;
	using namespace std;

	Integer n = testIn.integer(MIN_N, MAX_N+1);
	testIn.space();
	Integer s = testIn.integer(MIN_S, MAX_S+1);
	testIn.newline();
	set<string> spells;
	Integer total = 0;
	for(Integer i = 0; i < s; i++){
		string spell = testIn.string(regex("[A-Z][a-z]*"), 1, MAX_LEN+1);
		if(spells.contains(spell)){
			juryOut << "spell name " << spell << " appears multiple times in the beginning" << WA;
		}
		spells.insert(spell);
		if(i < s-1) testIn.space();
	}
	testIn.newline();
	for (Integer i = 0; i < n; ++i) {
		Integer si = testIn.integer(0, s+1);
		if(si > 0){
			set<string> spellsInLine;
			for(Integer j = 0; j < si; j++){
				testIn.space();
				string spell = testIn.string();
				total += spell.size();
				if(!spells.contains(spell)){
					juryOut << "spell name " << spell << " didn't appear in the beginning" << WA;
				}
				if(spellsInLine.contains(spell)){
					juryOut << "spell name " << spell << " appears mutliple times for a student" << WA;
				}
				spellsInLine.insert(spell);
			}
		}
		testIn.newline();
	}
	if(total > TOTAL_LEN){
		juryOut << "total length of spells " << total << " exceeds the maximum allowed length of " << TOTAL_LEN << WA;
	}
	testIn.eof();
	return AC;
}
