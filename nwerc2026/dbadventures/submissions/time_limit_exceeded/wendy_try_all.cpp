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

    ll n;
    cin >> n;
    vl p(n), q(n);
    for0(i, n) {
        cin >> p[i];
        p[i]--;
    }
    for0(i, n) {
        cin >> q[i];
        q[i]--;
    }
    ll best = 0;
    for0(i, n) {
        rotate(p.begin(), p.begin() + 1, p.end());
        ll count = 0;
        for0(i, n) count += p[i] == q[i];
        best = max(best, count);
    }
    cout << n - best << endl;
}
