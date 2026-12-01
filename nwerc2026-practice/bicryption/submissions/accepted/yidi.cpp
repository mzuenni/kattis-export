#include <iostream>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

int main() {
    cin.tie(0)->sync_with_stdio(0);

    auto trans = [&](string s, int x) {
        for (char& c : s) {
            c += x;
            if (c < 'a') c += 26;
            if (c > 'z') c -= 26;
        }
        return s;
    };

    string name, s;
    cin >> name >> s;
    

    if (name == "Anna") cout << trans(s, -1) << ' ' << trans(s, 1) << endl;
    if (name == "Ben") cout << trans(s, -2) << ' ' << trans(s, 2) << endl;
    if (name == "Charlotte") {
        string t;
        cin >> t;
        int diff = abs(s[0] - t[0]);
        if (diff < 5 != s < t) swap(s, t);
        if (diff == 2 || diff == 24) diff = 1;
        else diff = 2;
        s = trans(s, diff);

        cout << (diff == 1 ? "Anna" : "Ben") << ' ' << s << endl;
    }
}
