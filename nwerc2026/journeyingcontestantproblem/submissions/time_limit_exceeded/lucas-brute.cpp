#include <algorithm>
#include <iostream>
#include <iterator>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using ll = long long;
#define sz(x) (int)size(x)
#define all(x) (x).begin(), (x).end()

constexpr ll inf = 1e18;
int n, m;

int main(){
	cin >> n >> m;
	vector<vector<pair<int, ll>>> g(n);
	for(int i = 0; i < m; i++){
		int u, v; ll w;
		cin >> u >> v >> w;
		u--, v--;
		g[u].emplace_back(v, w);
	}
	for(int u = 0; u < n; u++){
		sort(all(g[u]), [&](pair<int, ll> a, pair<int, ll> b){return a.second < b.second;});
	}
	vector<int> ans;
	for(int s = 0; s < n; s++){
		vector<ll> dist(n, inf);
		dist[s] = 0;
		{
			int u = s;
			for(int i = 1; i < n; i++){
				for(auto [v, w] : g[u]){
					if(dist[v] == inf){
						dist[v] = dist[u] + w;
						u = v;
						break;
					}
				}
			}
		}
		if(*max_element(all(dist)) == inf) continue;
		bool bad = false;
		for(int u = 0; u < n; u++){
			for(auto [v, w] : g[u]){
				if(dist[u] + w < dist[v]) bad = true;
			}
		}
		if(!bad) ans.push_back(s);
	}
	cout << sz(ans) << "\n";
	for(int u : ans) cout << u+1 << " "s.substr(u == ans.back());
	cout << "\n";
}