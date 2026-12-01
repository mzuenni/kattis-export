#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> dishes(n);
    for (int &d : dishes) cin >> d;
    sort(dishes.begin(), dishes.end());

    vector<pair<int, int>> ranges;
    int first = n;
    for (int i = 0; i < n; ++i) {
        int needed = max(0, 2 * (i + 1 - dishes[i]));
        if (needed > i + 1) {
            cout << "impossible\n";
            return 0;
        }
        if (needed) {
            int start = i + 1 - needed;
            ranges.emplace_back(start, needed);
            first = min(first, start + 1);
        }
    }
    if (ranges.empty()) {
        cout << "possible\n";
        return 0;
    }

    auto used = [&](int t) {
        ll total = 0;
        for (auto [start, needed] : ranges)
            total += min(needed, max(0, t - start));
        return total;
    };

    // Wrong: separate groups of dishes can create multiple demand peaks.
    // Assume used(t) / t is unimodal and find its maximum by ternary search.
    int lo = first, hi = n;
    while (hi - lo > 3) {
        int a = lo + (hi - lo) / 3;
        int b = hi - (hi - lo) / 3;
        if (used(a) * b <= used(b) * a)
            lo = a + 1;
        else
            hi = b - 1;
    }
    for (int t = lo; t <= hi; ++t) {
        if (used(t) > 1LL * k * t) {
            cout << "impossible\n";
            return 0;
        }
    }
    cout << "possible\n";
}
