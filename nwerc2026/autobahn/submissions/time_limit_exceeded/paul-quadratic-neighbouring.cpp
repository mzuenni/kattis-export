#include <bits/stdc++.h>
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    map<int,vector<int>> cars;
    while (n--) {
        int x, v;
        cin >> x >> v;
        cars[v].push_back(x);
    }

    vector<pair<int,vector<int>>> cars_vec(begin(cars), end(cars));

    double res = 0;
    for (int i = 1; i < int(cars_vec.size()); i++) {
        auto [v, cs] = cars_vec[i-1];
        auto [w, ds] = cars_vec[i];
        for (int x: cs) for (int y: ds) {
            res = max(res, double(y-x) / (v-w));
        }
    }
    cout << fixed << setprecision(20) << res << '\n';
}
