#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)size(x)
using ll = long long;

int main(){
	int n, m, k;
	cin >> n >> m >> k;
	vector<vector<int>> g(n);
	for(int it = 0; it < m; it++){
		int s;
		cin >> s;
		vector<int> a(s);
		for(int &e : a) cin >> e, e--;
		vector<int> b = a;
		reverse(all(b));
		a.insert(a.end(), b.begin()+1, b.end()-1);
		for(int i = 0; i < sz(a); i++){
			int u = a[i];
			int v = a[(i+k)%sz(a)];
			g[u].push_back(v);
			g[v].push_back(u);
		}
	}
	vector<bool> vis(n);
	auto dfs = [&](auto&& self, int u) -> void {
		vis[u] = true;
		for(int v : g[u]){
			if(!vis[v]) self(self, v);
		}
	};
	dfs(dfs, 0);
	if(vis[n-1]) cout << "possible\n";
	else cout << "impossible\n";
}
