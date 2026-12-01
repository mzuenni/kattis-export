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

    vector<int> cap;
    for (int i = 0; i < n; i++) {
        cap.push_back(k);
        int need = 2 * max(0, i+1-d[i]);
        for (int j = i; j >= 0; j--) {
            if (need == 0) break;
            if (cap[j] > 0) cap[j]--, need--;
        }
        if (need > 0) return false;
        sort(begin(cap), end(cap));
    }
    return true;
}

int main() {
    cout << (solve() ? "possible" : "impossible") << '\n';
}
