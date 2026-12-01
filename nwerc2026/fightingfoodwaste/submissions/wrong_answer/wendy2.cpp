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
    ll prefixSum = 0;
    ll freeDays = 0;
    for0(i, n) {
        prefixSum += fridgeDays[i];
        if (fridgeDays[i] > freeDays + 1 || prefixSum > k * (freeDays + 1)) {
            cout << "impossible" << endl;
            return 0;
        }
        // if (i > 0) {
            ll leftAfterDistribution = prefixSum % (freeDays + 1);
            ll fullTowers = 0;
            if (prefixSum / (freeDays + 1) == k - 1) fullTowers = leftAfterDistribution;
            else if (prefixSum / (freeDays + 1) == k) fullTowers = freeDays + 1;
            prefixSum -= fullTowers * k;
            freeDays -= fullTowers;
        // }
        freeDays++;
    }
    cout << "possible" << endl;
}
