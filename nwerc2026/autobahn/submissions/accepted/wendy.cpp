#include <algorithm>
#include <iostream>
#include <vector>
#include <iomanip>

#define f(i, s, k, l) for (int i = s; i < k; i += l)
#define for0(i, k) f(i, 0, k, 1)

#define pl pair<long long, long long>
#define pb push_back
#define vl vector<long long>
#define vi vector<int>
#define sz(x) (ll)(x).size()

using namespace std;
using ll = long long;
using ld = long double;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;
    vector<pl> car(n);
    for0(i, n) cin >> car[i].second >> car[i].first;
    sort(car.begin(), car.end());
    ld l = 0;
    ld r = 2 * 1e9;
    for0(i, 200) {
        ld t = (l + r) / 2.0;
        bool sorted = true;
        for0(i, n - 1) {
            if (car[i].first * t + car[i].second > car[i + 1].first * t + car[i + 1].second) sorted = false;
        }
        if (sorted) r = t;
        else l = t;
    }
    cout << fixed << setprecision(10) << l << endl;
}
