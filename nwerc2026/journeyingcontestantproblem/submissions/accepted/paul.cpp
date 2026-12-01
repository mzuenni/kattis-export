#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;
using i64 = long long;

const int N = 2e5 + 10, K = 3;
const i64 MOD[K] = {i64(1e9) + 7, i64(1e9) + 9, 998'244'353};
const i64 BASE[K] = {123, 456, 789};
i64 POW[K][N];

void precalc() {
    for (int k = 0; k < K; k++) {
        POW[k][0] = 1;
        for (int n = 1; n < N; n++) {
            POW[k][n] = BASE[k] * POW[k][n-1] % MOD[k];
        }
    }
}

struct set_hash {
    i64 h[K] = {};

    void add(int a) {
        for (int k = 0; k < K; k++) {
            h[k] = (h[k] + POW[k][a]) % MOD[k];
        }
    }
};

set_hash operator+(set_hash s, set_hash t) {
    set_hash u;
    for (int k = 0; k < K; k++) {
        u.h[k] = (s.h[k] + t.h[k]) % MOD[k];
    }
    return u;
}

set_hash operator-(set_hash s, set_hash t) {
    set_hash u;
    for (int k = 0; k < K; k++) {
        u.h[k] = (s.h[k] - t.h[k] + MOD[k]) % MOD[k];
    }
    return u;
}

bool operator<(set_hash s, set_hash t) {
    return memcmp(&s, &t, sizeof(s)) < 0;
}

bool operator==(set_hash s, set_hash t) {
    return memcmp(&s, &t, sizeof(s)) == 0;
}

const i64 oo = 1e18;

tuple<vector<i64>, vector<int>, vector<set_hash>>
        dijkstra(vector<vector<pair<int, i64>>> adj, int s) {
    int n = adj.size();
    vector<i64> dist(n, oo);
    vector<int> pred(n, -1);
    vector<set_hash> hash(n);
    set<pair<i64, int>> todo;
    auto consider = [&](int a, i64 d, int p) {
        bool update = false;
        if (d < dist[a]) {
            todo.erase({dist[a], a});
            dist[a] = d;
            todo.insert({dist[a], a});
            update = true;
        }
        if (update || (d == dist[a] && (pred[a] < 0 || dist[p] > dist[pred[a]]))) {
            pred[a] = p;
            if (p >= 0) hash[a] = hash[p];
            hash[a].add(a);
        }
    };

    consider(s, 0, -1);
    while (!todo.empty()) {
        int a = begin(todo)->second;
        todo.erase(begin(todo));
        for (auto [b, c]: adj[a]) {
            consider(b, dist[a]+c, a);
        }
    }
    return {dist, pred, hash};
}

int main() {
    precalc();

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, i64>>> adj(n), radj(n);
    while (m--) {
        int a, b, c;
        cin >> a >> b >> c;
        a--, b--;
        adj[a].emplace_back(b, c);
        radj[b].emplace_back(a, c);
    }

    int s = n/2;
    auto [dist, pred, hash] = dijkstra(adj, s);
    auto [rdist, rpred, rhash] = dijkstra(radj, s);

    set_hash goal;
    for (int a = 0; a < n; a++) goal.add(a);
    goal.add(s);

    map<set_hash, int> hash_inv;
    vector<vector<int>> children(n);
    for (int a = 0; a < n; a++) {
        hash_inv[hash[a]] = a;
        if (rpred[a] >= 0) children[rpred[a]].push_back(a);
    }

    int badness = 0;
    vector<int> res, mark(n);
    auto rec = [&](const auto &self, int a) -> void {
        mark[a] = 1;
        for (auto [b, c]: adj[a]) {
            if (!mark[b] && c < rdist[a] + dist[b]) badness++;
        }
        for (auto [b, c]: radj[a]) {
            if (mark[b] && c < rdist[b] + dist[a]) badness--;
        }
        if (badness == 0) {
            set_hash need = goal - rhash[a];
            if (hash_inv.count(need)) res.push_back(a);
        }
        for (int b: children[a]) {
            self(self, b);
        }
        mark[a] = 0;
        for (auto [b, c]: adj[a]) {
            if (!mark[b] && c < rdist[a] + dist[b]) badness--;
        }
        for (auto [b, c]: radj[a]) {
            if (mark[b] && c < rdist[b] + dist[a]) badness++;
        }
    };
    rec(rec, s);

    cout << res.size() << '\n';
    for (int a: res) cout << a+1 << ' ';
    cout << '\n';
}
