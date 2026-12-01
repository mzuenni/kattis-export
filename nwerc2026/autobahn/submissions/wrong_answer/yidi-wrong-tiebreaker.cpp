#include <iostream>
#include <algorithm>
#include <vector>
#include <iomanip>
#include <array>
#include <set>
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
    set<array<int, 2>> st;
    for (auto [x, v] : a) {
        auto it = st.lower_bound({v-1, 0});
        if (it != st.begin()) {
            auto [v2, x2] = *prev(it);
            ans = max(ans, (x - x2) / (double)(v - v2));
        }
        st.insert({v, x});
    }
    cout << setprecision(10) << ans << '\n';
}
