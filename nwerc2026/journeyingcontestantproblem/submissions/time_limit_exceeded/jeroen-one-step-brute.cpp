#pragma GCC optimize("O3")
#include <iterator>
#pragma GCC target("avx2")
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <queue>
#include <unordered_set>
using namespace std;
typedef vector<vector<pair<int,int>>> G;
typedef long long ll;
typedef unsigned long long ull;

const ll oo = 1e18;

struct E {
    ll d;
    int at;
    bool operator<(const E& o) const {
        return d>o.d;
    }
};

auto dijkstra(const G& adj, int s) { 
    int n = adj.size();
    priority_queue<E> pq;
    vector<ll> d(n,oo);
    vector<int> par(n,-1);
    d[s]=0;
    pq.push({0,s});
    while(!pq.empty()) {
        auto e = pq.top(); pq.pop();
        if(e.d!=d[e.at]) continue;
        for(auto [to,w] : adj[e.at]) {
            if(d[to]>d[e.at]+w) {
                d[to]=d[e.at]+w;
                pq.push({d[e.at]+w,to});
            }
            if(d[to]==d[e.at]+w) { // important to update parent always, to not keep shortcut edges as parents
                par[to]=e.at;
            }
        }
    }
    return pair{d,par};
}
const int N = 2e5;
int d[N],vis[N];
int main() {
    int n,m; cin >> n >> m;
    G adj(n),rev(n);
    for(int i=0;i<m;++i) {
        int u,v,w; cin >> u >> v >> w;
        --u,--v;
        adj[u].push_back({v,w});
        rev[v].push_back({u,w});
    }
    
    auto [df,pf] = dijkstra(adj,0);
    auto [db,pb] = dijkstra(rev,0);
    vector<vector<int>> tree(n);
    for(int i=1;i<n;++i) {
        tree[pf[i]].push_back(i);
    }
    auto dfs = [&](auto&& self, int at) -> void {
        for(int to : tree[at]) {
            d[to]=d[at]+1;
            self(self,to);
        }
    };
    dfs(dfs,0);
    
    tree.assign(n,{});
    for(int i=1;i<n;++i) {
        tree[pb[i]].push_back(i);
    }


    vector<int> bad(n);
    int totalbad=0;
    vector<int> ans, d2(n);
    auto dfs2 = [&](auto&& self, int at) -> void {
        totalbad-=bad[at];
        vis[at]=1;
        for(auto [to,w] : adj[at]) {
            if(db[at]+df[to]>w) {
                if(!vis[to]) {
                    totalbad++;
                }
                bad[to]++;
            }
        }
        if(!totalbad) {
            int mx=0; // only here do O(n^2) work.
            for(int i=0;i<n;++i) if(!vis[i]) mx=max(mx,d[i]);
            if(mx+d2[at] == n-1) ans.push_back(at+1);
        }
        for(int to : tree[at]) {
            d2[to]=d2[at]+1;
            self(self,to);
        }
        for(auto [to,w] : adj[at]) {
            if(db[at]+df[to]>w) {
                if(!vis[to]) {
                    totalbad--;
                }
                bad[to]--;
            }
        }
        vis[at]=0;
        totalbad+=bad[at];
    };
    dfs2(dfs2,0);
    cout << ans.size() << '\n';
    for(auto i : ans) cout << i << ' ';
    cout << '\n';
    
}