#include <bits/stdc++.h>
#include <cassert>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

using ull = uint64_t;
struct BigInt {
    using uint = uint32_t;
    static constexpr uint B = 1e9;
    vector<uint> a = vector<uint>(1);

    BigInt& operator+=(ull x) {
        for (int i=0; i<ssize(a) && x > 0; i++) {
            x += a[i];
            a[i] = x % B;
            x /= B;
        }
        if (x) a.push_back(x);
        return *this;
    }

    BigInt operator*(ull x) const {
        BigInt ans = *this;
        ull y = 0;
        for (int i=0; i<ssize(a); i++) {
            y += a[i] * x;
            ans.a[i] = y % B;
            y /= B;
        }
        if (y) ans.a.push_back(y);
        return ans;
    }

    bool operator<(const BigInt& y) const {
        if (ssize(a) != ssize(y.a)) return ssize(a) < ssize(y.a);
        for (int i=ssize(a)-1; i>=0; i--) if (a[i] != y.a[i]) return a[i] < y.a[i];
        return false;
    }

    friend std::ostream& operator<<(std::ostream& out, const BigInt& x) {
        out << x.a.back();
        out << setfill('0');
        for (int i=ssize(x.a)-2; i>=0; i--) out << setw(9) << x.a[i];
        return out;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k;
    cin >> n >> k;
    vector<vector<int>> g(n);
    for (int i=1; i<n; i++) {
        int p;
        cin >> p;
        g[p-1].push_back(i);
    }

    vector dp(n, vector<BigInt>(k+1));
    vector<int> sz(n, 1);
    auto dfs = [&](auto& self, int u, int d=1) -> void {
        for (int v : g[u]) {
            self(self, v, d+1);
            sz[u] += sz[v];
        }
        dp[u][0] += sz[u];
        for (int v : g[u]) {
            for (int i=0; i<=k; i++) {
                for (int j=0; i+j<=k && j<=(k+d-1)/d; j++) {
                    BigInt val = dp[v][i] * ull(j+1);
                    val += sz[u] - sz[v];
                    dp[u][i+j] = max(dp[u][i+j], val);
                }
            }
        }
    };
    dfs(dfs, 0);
    cout << dp[0][k] << '\n';
}
