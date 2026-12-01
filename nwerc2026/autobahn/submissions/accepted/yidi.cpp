#include <iostream>
#include <algorithm>
#include <vector>
#include <iomanip>
#include <array>
#include <map>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;
    vector<array<int, 2>> a(n);
    for (auto& [x, v] : a) cin >> x >> v, x = -x;
    sort(all(a));

    double ans = 0;
    map<int, int> mp;
    for (auto [x, v] : a) {
        auto it = mp.lower_bound(v);
        if (it != mp.begin()) {
            auto [v2, x2] = *prev(it);
            ans = max(ans, (x - x2) / (double)(v - v2));
        }
        if (!mp.count(v)) mp[v] = x;
    }
    cout << setprecision(10) << ans << '\n';
}
