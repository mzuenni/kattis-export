// Greedy insertion: start with all land and put the water cells back one at a time, whenever the
// map stays valid, ordered by (y - x) mod 4, i.e. every fourth diagonal first.
// Wrong: a cell that was put back can block up to four cells that come later, so the scan only
// guarantees 20%.
// The only test case that rejects this is manual7.
#include <bits/stdc++.h>
using namespace std;
int h, w;
vector<string> g;
const int dy[] = {-1, 0, 1, 0}, dx[] = {0, 1, 0, -1};
typedef vector<pair<int, int>> Order;

pair<int, vector<string>> greedy(const Order &order) {
    vector<string> o(h, string(w, '#'));
    vector<vector<char>> cnt(h, vector<char>(w, 0)); // water neighbours in the output
    int kept = 0;
    for (auto [y, x] : order) {
        if (g[y][x] != '.') continue;
        bool ok = true;
        for (int d = 0; d < 4; d++) {
            int ny = y + dy[d], nx = x + dx[d];
            if (ny < 0 || nx < 0 || ny >= h || nx >= w) continue;
            if (o[ny][nx] == '#' && cnt[ny][nx] >= 1) ok = false;
        }
        if (!ok) continue;
        o[y][x] = '.';
        kept++;
        for (int d = 0; d < 4; d++) {
            int ny = y + dy[d], nx = x + dx[d];
            if (ny < 0 || nx < 0 || ny >= h || nx >= w) continue;
            cnt[ny][nx]++;
        }
    }
    return {kept, o};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> h >> w;
    g.resize(h);
    for (auto &s : g) cin >> s;
    vector<Order> orders;
    {
        // cells with (1*y + 3*x) mod 4 == 0 first, then residue 1, ...
        Order o;
        for (int r = 0; r < 4; r++)
            for (int y = 0; y < h; y++) for (int x = 0; x < w; x++)
                if ((1 * y + 3 * x) % 4 == r) o.push_back({y, x});
        orders.push_back(o);
    }
    pair<int, vector<string>> best = {-1, {}};
    for (auto &ord : orders) {
        auto r = greedy(ord);
        if (r.first > best.first) best = r;
    }
    for (auto &s : best.second) cout << s << "\n";
}
