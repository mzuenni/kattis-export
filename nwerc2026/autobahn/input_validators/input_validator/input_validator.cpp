#include "validation.h"
#include <vector>

const int maxn = 150000;
const int maxv = 1e9;
int main(int argc, char *argv[]) {
    InputValidator v(argc, argv);
    int n = v.read_integer("n", 2, maxn);
    v.newline();
    std::vector<std::pair<int,int>> xv;
    xv.reserve(n);
    for(int i=0;i<n;++i) {
        int x = v.read_integer("x",1,maxv);
        v.space();
        int myv = v.read_integer("v",1,maxv);
        v.newline();
        xv.push_back({x,myv});
    }
    sort(begin(xv),end(xv));
    bool overtake=0;
    for(int i=0;i+1<n;++i) {
        if(xv[i].second>xv[i+1].second) overtake=1;
        v.check(xv[i].first!=xv[i+1].first,"no two cars should have the same starting position");
    }
    v.check(overtake, "At least one car should overtake another");
    v.eof_and_AC();
}
