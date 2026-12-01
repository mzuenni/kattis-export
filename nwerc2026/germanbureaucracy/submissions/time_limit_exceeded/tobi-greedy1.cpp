#pragma GCC optimize("O3")
#include<bits/stdc++.h>
#define rep(i, a, b) for (ll i = (a); i < (b); i++)
using namespace std;
using ll = long long;
using vi = vector<ll>;
using pii = pair<ll, ll>;

mt19937 rng(0);

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cin.exceptions(cin.failbit);

    ll n, m; cin >> n >> m;
    vector<string> s(n);
    rep(i,0,n) cin >> s[i];

    ll water = 0;
    rep(i,0,n) water += ranges::count(s[i], '.');

    vector<pii> dirs = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    vector<pii> squares;
    rep(i,0,n) rep(j,0,m) squares.emplace_back(i, j);

    for (;;) {
        auto t = s;
        bool changed = false;
        do {
            changed = false;
            ranges::shuffle(squares, rng);
            for (auto [i, j] : squares) {
                if (t[i][j] == '.') continue;
                vi rays;
                for (auto [dx, dy] : dirs) {
                    ll x = i+dx, y = j+dy, d = 0;
                    while (0 <= x && x < n && 0 <= y && y < m && t[x][y] == '.')
                        x += dx, y += dy, d++;
                    rays.push_back(d);
                }
                vi ind{0, 1, 2, 3};
                ranges::sort(ind, {}, [&](ll i){ return rays[i]; });
                ind.pop_back();
                for (ll k : ind) {
                    auto [dx, dy] = dirs[k];
                    ll x = i+dx, y = j+dy;
                    while (0 <= x && x < n && 0 <= y && y < m && t[x][y] == '.')
                        t[x][y] = '#', x += dx, y += dy, changed = true;
                }
            }
        } while (changed);
        ll remaining = 0;
        rep(i,0,n) remaining += ranges::count(t[i], '.');
        if (4*remaining >= water) {
            rep(i,0,n) cout << t[i] << '\n';
            return 0;
        }
    }

    return 0;
}