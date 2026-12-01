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
    vl p(n), q(n), seat(n);
    for0(i, n) {
        cin >> p[i];
        p[i]--;
        seat[p[i]] = i;
    }
    for0(i, n) {
        cin >> q[i];
        q[i]--;
    }
    ll best = 0;

    random_device dev;
    mt19937 rng(dev());
    std::uniform_int_distribution<std::mt19937::result_type> randInd(0, n - 1);
    vector<bool> seen(n, false);
    ll it = 0;
    for0(i, 1000) {
        ll indexInQ = randInd(rng);
        ll indexInP = seat[q[indexInQ]];
        if (seen[(indexInQ - indexInP + n) % n]) continue;
        seen[(indexInQ - indexInP + n) % n] = true;
        vl copy = q;
        rotate(copy.begin(), copy.begin() + (indexInQ - indexInP + n) % n, copy.end());
        ll count = 0;
        for0(i, n) count += p[i] == copy[i];
        best = max(best, count);
    }
    cout << n - best << endl;
}
