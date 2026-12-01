#include <bits/stdc++.h>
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

    ll n, p, q;
    cin >> n;
    vl seat(n), away(n, 0), away2(n, 0);
    for0(i, n) {
        cin >> p;
        seat[p - 1] = i;
    }
    vl seat2 = seat;
    reverse(seat2.begin(), seat2.end());
    for0(i, n) {
        cin >> q;
        away[(i - seat[q - 1] + n) % n]++;
        away2[(i - seat2[q - 1] + n) % n]++;
    }
    cout << n - max(*max_element(away.begin(), away.end()), *max_element(away2.begin(), away2.end())) << endl;
}
