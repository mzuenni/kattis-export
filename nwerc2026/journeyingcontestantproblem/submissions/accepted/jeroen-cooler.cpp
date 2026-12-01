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
        tree[pb[i]].push_back(i);
    }

    vector<int> bad(n), vis(n), deg(n);
    for(int i=1;i<n;++i) deg[pf[i]]++;
    int leaf=0;
    for(int i=0;i<n;++i) leaf+=deg[i]==0;
    int totalbad=0;
    vector<int> ans;
    auto dfs2 = [&](auto&& self, int at) -> void {
        totalbad-=bad[at];
        leaf-=deg[at]==0;
        if(at>0) {
            int par = pf[at];
            if(--deg[par]==0 and !vis[par]) {
                leaf++;
            }
        }
        vis[at]=1;
        for(auto [to,w] : adj[at]) {
            if(db[at]+df[to]>w) {
                if(!vis[to]) {
                    totalbad++;
                }
                bad[to]++;
            }
        }


        if(!totalbad and leaf<=1) {
            ans.push_back(at+1);
        }
        for(int to : tree[at]) {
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
        if(at>0) {
            int par = pf[at];
            if(++deg[par]==1 and !vis[par]) {
                leaf--;
            }
        }
        leaf+=deg[at]==0;
        totalbad+=bad[at];
    };
    dfs2(dfs2,0);
    cout << ans.size() << '\n';
    for(auto i : ans) cout << i << ' ';
    cout << '\n';
    
}