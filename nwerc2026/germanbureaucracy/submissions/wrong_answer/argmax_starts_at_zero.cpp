// Intended solution, 1-indexed.
// Bug: the search for the best class starts with `best = 0` and looks at the classes 1 to 3 only,
// so class 0 is printed only if all other classes are empty.
// The only test case that rejects this is chess-plus-one (the second one).
#include <bits/stdc++.h>
using namespace std;

int h, w, cnt[4];
char g[1005][1005];

int cls(int i, int j) { return 2 * (i % 2) + (i / 2 + j / 2) % 2; }

int main() {
	scanf("%d %d", &h, &w);
	for (int i = 1; i <= h; i++) scanf("%s", g[i] + 1);
	for (int i = 1; i <= h; i++)
		for (int j = 1; j <= w; j++)
			if (g[i][j] == '.') cnt[cls(i, j)]++;
	int best = 0, arg = 0;
	for (int k = 1; k < 4; k++)
		if (cnt[k] > best) best = cnt[k], arg = k;
	for (int i = 1; i <= h; i++) {
		for (int j = 1; j <= w; j++)
			if (cls(i, j) != arg) g[i][j] = '#';
		puts(g[i] + 1);
	}
}
