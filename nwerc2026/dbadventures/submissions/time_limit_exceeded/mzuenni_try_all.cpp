#pragma GCC optimize("Ofast")
#pragma GCC optimize ("unroll-loops")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")

#include <bits/stdc++.h>
#include <cassert>
using namespace std;

#define all(x) begin(x), end(x)
#define sz(x) (ll)(x).size()

using ll = long long;
using ld = long double;

int main(int argc, char **argv) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n, -1), b(2*n, -2);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        x--;
        a[i] = x;
    }
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        x--;
        b[i] = b[i+n] = x;
    }

    int ma = 0;
    for (int offset = 0; offset < n; offset++) {
        int cur = 0;
        for (int i = 0; i < n; i++) cur += a[i] == b[i+offset];
        ma = max(ma, cur);
    }
    cout << n - ma << endl;
}
