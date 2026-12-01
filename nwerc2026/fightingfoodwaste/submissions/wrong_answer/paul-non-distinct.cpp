#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
using i64 = long long;

bool solve() {
    int n, k;
    cin >> n >> k;

    vector<int> d(n);
    for (int &x: d) cin >> x;
    sort(begin(d), end(d));

    i64 a = 0, b = 0;
    for (int i = 0; i < n; i++) {
        a += 2 * max(0, i+1-d[i]);
        b += min(i+1, k);
        if (a > b) return false;
    }
    return true;
}

int main() {
    cout << (solve() ? "possible" : "impossible") << '\n';
}
