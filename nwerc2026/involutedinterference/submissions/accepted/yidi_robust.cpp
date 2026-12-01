// yidi.cpp with one addition: Carol only accepts a reading if every bit equals the AND of its
// two copies (see the comment there). Without it, a wrong guess of the colliding slots can
// reproduce the sync pattern and still corrupt the message.
#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

constexpr int N = 251;
constexpr int B = 85;
const string NAME1 = "Alice", NAME2 = "Bob", NAME3 = "Carol";
mt19937_64 rng(43);

int main() {
    cin.tie(0)->sync_with_stdio(0);

    assert((N+B) % 6 == 0);
    string pat1(B, '0'), pat2(B, '0');
    vector<int> pat3(N);
    for (int i=0; i<B; i++) pat1[i] += rng() & 1;
    for (int i=0; i<B; i++) pat2[i] += rng() & 1;
    for (int i=0; i<N; i++) pat3[i] = rng() & 1;

    string name, s;
    cin >> name >> s;
    if (name == NAME1 || name == NAME2) {
        s += '1';
        while (ssize(s) < N) s += '0';
        for (int i=0; i<N; i++) s[i] ^= pat3[i];
        s = (name == NAME1 ? pat1 : pat2) + s;

        int f = name == NAME1 ? 2 : 3;
        string t(f*(N+B), '0');
        for (int i=0; i<N+B; i++) t[f*i] = s[i];
        string t2 = t;
        rotate(t2.begin(), t2.begin() + f, t2.end());
        cout << t + t2 << '\n';
    } else if (name == NAME3) {
        string ans1, ans2;
        for (int f : {2, 3}) {
            int n = 2 * f * (N+B);
            for (int skip : {0, 1, 2}) {
                if (f == 3 && skip == 2) continue;
                for (int i=0; i<n; i++) {
                    string t(N+B, '?');;
                    for (int j=0; j<n; j+=f) {
                        if (j < f * (N+B)) {
                            if (j/f % (5 - f) != skip) t[j/f] = s[(i+j) % n];
                        } else {
                            int tj = j - f * (N + B);
                            if ((tj/f+1) % (5-f) == skip) t[(tj/f+1)%(N+B)] = s[(i+j) % n];
                        }
                    }
                    // A collision can turn a 0 into a 1 but never a 1 into a 0, and every bit has
                    // one copy without a collision. So each bit must equal the AND of its two copies.
                    bool consistent = true;
                    for (int k=0; k<N+B && consistent; k++) {
                        char first = s[(i + f*k) % n];
                        char second = s[(i + f*(N+B) + f*((k+N+B-1) % (N+B))) % n];
                        consistent = t[k] == min(first, second);
                    }
                    if (consistent && t.substr(0, B) == pat1) ans1 = t.substr(B);
                }
            }
            swap(ans1, ans2);
            swap(pat1, pat2);
        }
        for (string t : {ans1, ans2}) {
            assert(!t.empty());
            for (int i=0; i<ssize(t); i++) t[i] ^= pat3[i];
            while (t.back() == '0') t.pop_back();
            t.pop_back();
            cout << t << '\n';
        }
    } else assert(false);
}
