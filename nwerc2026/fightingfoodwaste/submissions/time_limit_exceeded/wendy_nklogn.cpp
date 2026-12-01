#include <algorithm>
#include <iostream>
#include <vector>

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

    ll n, k;
    cin >> n >> k;
    vl dishes(n), fridgeDays(n);
    for0(i, n) cin >> dishes[i];
    sort(dishes.begin(), dishes.end());
    for0(i, n) fridgeDays[i] = max(0ll, 2 * (i + 1 - dishes[i]));
    vl a(n, 0);
    for0(i, n) {
        if (fridgeDays[i] > i + 1) {
            cout << "impossible" << endl;
            return 0;
        }
        for0(j, fridgeDays[i]) {
            a[i - j]++;
            if (a[i - j] > k) {
                cout << "impossible" << endl;
                return 0;
            }
        }
        sort(a.begin(), a.end(), greater<ll>{});

    }
    cout << "possible" << endl;
}
