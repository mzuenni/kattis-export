#include "validation.h"

#include <algorithm>
#include <set>
#include <utility>
#include <vector>

using ll = long long;
using vi = std::vector<int>;
using vvi = std::vector<vi>;
using std::min;
#define sz(x) static_cast<int>((x).size())
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
vi scc(const vvi& adj) {
    int n = sz(adj), t = 0, c = 0;
    vi a(n), b(n), z(n);
    auto f = [&](const auto &f, int u) {
        if (b[u]) return;
        z[t] = u;
        b[u] = ++t;
        for (ll v : adj[u])
            f(f, v), b[u] = min(b[u], b[v]);
        if (u == z[b[u] - 1] && --c) while (b[u] <= t)
            a[z[--t]] = ~c, b[z[t]] = 1e9;
    };
    rep(u, 0, n) f(f, u);
    return a;
}

const int N = 200'000;
const int M = 200'000;
const int W = 1'000'000'000;

int main(int argc, char* argv[]) {
    InputValidator v(argc, argv);

    int n = v.read_integer("n", 2, N);
    v.space();
    int m = v.read_integer("m", 2, M);
    v.newline();

    std::set<std::pair<int, int>> edges;
    std::vector<std::vector<int>> adj(n);
    for (int i = 0; i < m; i++) {
        int a = v.read_integer("a", 1, n);
        v.space();
        int b = v.read_integer("b", 1, n);
        v.space();
        v.read_integer("w", 1, W);
        v.newline();
        v.check(a != b, "no self-loops allowed");
        v.check(edges.emplace(a, b).second, "no multi-edges allowed");
        adj[a - 1].push_back(b - 1);
    }

    auto component = scc(adj);
    v.check(std::all_of(component.begin(), component.end(), [&](int c) {
        return c == component.front();
    }), "graph must be strongly connected");
}
