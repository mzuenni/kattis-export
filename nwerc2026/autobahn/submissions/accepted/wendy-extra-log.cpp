/*
Slightly modified solution that instead of checking if a sequence is sorted by a loop,
actually sorts the sequence and checks if the sequence stays the same
*/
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
    for0(i, 60) {
        ld t = (l + r) / 2.0;
        bool sorted = true;
        auto ncar = car;
        stable_sort(begin(ncar),end(ncar),[&](auto a, auto b) {
            return a.first*t+a.second < b.first*t+b.second;
        });

        if (car==ncar) r = t;
        else l = t;
    }
    cout << fixed << setprecision(10) << l << endl;
}
