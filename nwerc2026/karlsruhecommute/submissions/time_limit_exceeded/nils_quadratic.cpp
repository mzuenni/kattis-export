#include <bits/stdc++.h>
using namespace std;
     
#define rep(i, a, b) for(int i = a; i < (b); ++i)
#define trav(a, x) for(auto& a : x)
#define all(x) x.begin(), x.end()
#define sz(x) (int)(x).size()
typedef long long ll;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
 
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    
    int n,m,k;
    cin >> n >> m >> k;

    vector<vi> graph(n, vi());
    int nodes = n;

    rep(c1,0,m){
        int s;
        cin >> s;
        vi line(s);
        rep(c2,0,s){
            cin >> line[c2];
            line[c2]--;
        }

        vi mark_state(2*s-2, 0);

        rep(state, 0, 2*s-2){
            if(mark_state[state] == 0){
                int current = state;
                vi group;
                while(mark_state[current] == 0){
                    int node_i = current;
                    if(node_i >= s)node_i = 2*s-2-node_i;
                    group.push_back(line[node_i]);
                    mark_state[current] = 1;
                    current = (current+k) % (2*s-2);
                }

                trav(i, group){
                    graph[i].push_back(nodes);
                }
                nodes++;
                graph.push_back(group);
            }
        }
    }

    vi Q = {0};
    vi visited(nodes, 0);
    vi in_q(nodes, 0);
    in_q[0] = 1;
    bool done = 0;

    while(Q.size() > 0){
        int a = Q.back();
        Q.pop_back();
        if(visited[a] == 0){
            visited[a] = 1;
            trav(g, graph[a]){

                trav(b, graph[g]){
                    if(in_q[b] == 0){
                        in_q[b] = 1;
                        Q.push_back(b);
                        if(b == n-1){
                            done = 1;
                            break;
                        }
                    }
                }
                if(done == 1)break;
            }
        }
        if(done == 1)break;
    }

    if(done == 1){
        cout << "possible\n";
    }
    else{
        cout << "impossible\n";
    }

    return 0;
}