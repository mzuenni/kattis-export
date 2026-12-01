#include <iostream>
#include <algorithm>
#include <vector>
#include <iomanip>
using namespace std;
#define all(x) (x).begin(), (x).end()

int main(){
	int n, k;
	cin >> n >> k;
	vector<vector<int>> g(n);
	for(int i = 1; i < n; i++){
		int p;
		cin >> p;
		g[p-1].push_back(i);
	}
	vector<int> sub(n, 1);
	vector<vector<double>> dp(n, vector<double>(k+1, 1.0));
	for(int u = n-1; u >= 0; u--){
		for(int v : g[u]) sub[u] += sub[v];
		for(int v : g[u]){
			for(int i = 0; i <= k; i++){
				for(int j = 0; j <= i; j++){
					dp[u][i] = max(dp[u][i], dp[v][j] * (i-j+1) + sub[u]-sub[v]);
				}
			}
		}
	}
	cout << setprecision(10) << dp[0][k] << "\n";
}
