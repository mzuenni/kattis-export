#include <algorithm>
#include <iostream>
#include <map>
#include <vector>
using namespace std;

bool solve() {
    int n, k;
    cin >> n >> k;

    vector<int> d(n);
    for (int &x: d) cin >> x;
    sort(begin(d), end(d));

    map<int,int> cap;
    for (int i = 0; i < n; i++) {
        cap[k]++;
        int need = 2 * max(0, i+1-d[i]);
        map<int,int> stash;
        while (need > 0) {
            if (cap.empty()) return false;
            auto [m, have] = *rbegin(cap);
            if (m == 0) return false;
            int take = min(have, need);
            need -= take;
            cap[m] -= take;
            stash[m-1] += take;
            if (cap[m] == 0) cap.erase(m);
        }
        for (auto [m, have]: stash) {
            cap[m] += have;
        }
    }
    return true;
}

int main() {
    cout << (solve() ? "possible" : "impossible") << '\n';
}
