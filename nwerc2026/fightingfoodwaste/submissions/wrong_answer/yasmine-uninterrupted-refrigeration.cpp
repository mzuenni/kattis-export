#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> dishes(n);
    for (int &d : dishes) cin >> d;
    sort(dishes.begin(), dishes.end());

    priority_queue<int, vector<int>, greater<int>> free_at;
    for (int i = 0; i < min(n, k); ++i) free_at.push(0);

    for (int day = 1; day <= n; ++day) {
        int needed = max(0, 2 * (day - dishes[day - 1]));
        if (needed == 0) continue;

        // Wrong: reserve one uninterrupted block on the first available slot.
        int end = free_at.top() + needed;
        free_at.pop();
        if (end > day) {
            cout << "impossible\n";
            return 0;
        }
        free_at.push(end);
    }
    cout << "possible\n";
}
