#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

bool solve() {
    int n, k;
    cin >> n >> k;

    vector<int> d(n);
    for (int &x: d) cin >> x;
    sort(begin(d), end(d));

    vector<int> cap(k+1);
    for (int i = 0; i < n; i++) {
        cap[k]++;
        int need = 2 * max(0, i+1-d[i]);
        int stash = 0;
        for (int m = k; m > 0; m--) {
            int take = min(cap[m], need);
            need -= take;
            cap[m] += stash - take;
            stash = take;
            if (need == 0) {
                cap[m-1] += stash;
                break;
            }
        }
        if (need > 0) return false;
    }
    return true;
}

int main() {
    cout << (solve() ? "possible" : "impossible") << '\n';
}
