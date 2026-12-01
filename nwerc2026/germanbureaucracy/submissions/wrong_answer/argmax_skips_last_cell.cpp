// Intended solution with the grid stored as one string.
// Bug: the counting loop stops at h*w - 1 and never counts the bottom right cell. If that cell is
// water and its class would have won by exactly one cell, a class that keeps too little is printed.
// The only test case that rejects this is chess-plus-one (the first one).
#include <bits/stdc++.h>
using namespace std;
int main() {
	int h, w;
	cin >> h >> w;
	string g;
	for (int i = 0; i < h; i++) { string s; cin >> s; g += s; }
	auto cls = [&](int k) { int i = k / w, j = k % w; return 2 * (i % 2) + (i / 2 + j / 2) % 2; };
	int cnt[4] = {0, 0, 0, 0};
	for (int k = 0; k < h * w - 1; k++)
		if (g[k] == '.') cnt[cls(k)]++;
	int best = max_element(cnt, cnt + 4) - cnt;
	for (int k = 0; k < h * w; k++) {
		cout << (g[k] == '.' && cls(k) == best ? '.' : '#');
		if (k % w == w - 1) cout << '\n';
	}
}
