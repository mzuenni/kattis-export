#include <iostream>
#include <algorithm>
#include <vector>
#include <cassert>
using namespace std;
#define all(x) (x).begin(), (x).end()

vector<int> pi = {0, 0, 1, 1}, pj = {0, 1, 0, 1};

int main(){
	int h, w;
	cin >> h >> w;
	vector<string> a(h);
	for(int i = 0; i < h; i++) cin >> a[i];
	int need = 0;
	for(int i = 0; i < h; i++){
		for(int j = 0; j < w; j++) need += a[i][j] == '.';
	}
	for(int x = 0; x < 4; x++){
		for(int y = 0; y < 4; y++){
			vector<string> ans(h, string(w, '#'));
			int cnt = 0;
			for(int i = 0; i < h; i++){
				for(int j = 0; j < w; j++){
					if(a[i][j] == '#') continue;
					int r = (i+j) % 2;
					int vi = (i+j)/2, vj = (i-j+400000)/2;
					int gi = pi[x], gj = pj[x];
					if(r == 1) gi = pi[y], gj = pj[y];
					if(vi%2 == gi && vj%2 == gj){
						ans[i][j] = '.';
						cnt++;
					}
				}
			}
			if(4*cnt >= need){
				for(int i = 0; i < h; i++) cout << ans[i] << "\n";
				return 0;
			}
		}
	}
	assert(false);
}
