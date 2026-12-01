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

    int diff = 0;
    for (int i = 0; i < n; i++) {
        int need = 2 * max(0, i+1-d[i]);
        if (need > i+1) return false;
        diff += min(i+1, k) - need;
        if (diff < 0) return false;
    }
    return true;
}

int main() {
    cout << (solve() ? "possible" : "impossible") << '\n';
}
