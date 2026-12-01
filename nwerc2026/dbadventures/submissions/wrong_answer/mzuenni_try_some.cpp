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
    vector<int> posA(n), a(n), posB(n), b(2*n);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        x--;
        posA[x] = i;
        a[i] = x;
    }
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        x--;
        posB[x] = i;
        b[i] = b[i+n] = x;
    }

    vector<char> tried(n);
    vector<int> tries(n);
    iota(all(tries), 0);
    mt19937_64 rng(123456789);
    shuffle(all(tries), rng);
    int ma = 0;
    ll work = 0;
    for (int i = 0; i < n && work < 4'000'000'000; i++) {
        int j = tries[i];
        int offset = posB[j] - posA[j];
        if (offset < 0) offset += n;
        if (tried[offset]) continue;
        work += n;
        tried[offset] = true;
        int cur = 0;
        for (int j = 0; j < n; j++) cur += a[j] == b[j+offset];
        ma = max(ma, cur);
    }
    cout << n - ma << endl;
}
