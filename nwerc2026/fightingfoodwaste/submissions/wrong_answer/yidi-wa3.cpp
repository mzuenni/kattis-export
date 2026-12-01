#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>
#include <array>

using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

struct SegTree {
	using T = array<ll, 2>; using U = ll;
	int n;
	static constexpr T E = {0, (ll)1e9}; // Neutral element for combine
	static constexpr U UF = 0; // Unused value by updates
	vector<T> tree;
	int h;
	vector<U> lazy;

	SegTree(int sz, int k) : n(sz + 1), tree(2 * n, {k != 0, k}),
			h(__lg(2 * n)), lazy(n, UF) {
		for (int i = n - 1; i > 0; i--) {
			tree[i] = comb(tree[2 * i], tree[2 * i + 1]);
	}}

	T comb(T a, T b) {
        return {a[0] + b[0], min(a[1], b[1])};
    } // Modify this + E

	void apply(int i, U val) { // And this + UF
		tree[i][1] += val;
		if (i < n) lazy[i] += val; // Don't forget this
        if (tree[i][1] == 0) {
            if (i < n) {
                push_down(i);
                tree[i] = comb(tree[2 * i], tree[2 * i + 1]);
            }
            else tree[i] = E;
        }
	}

	void push_down(int i) {
		if (lazy[i] != UF) {
			apply(2 * i, lazy[i]);
			apply(2 * i + 1, lazy[i]);
			lazy[i] = UF;
	}}

	void push(int i) {
		for (int s = h; s > 0; s--) push_down(i >> s);
	}

	void build(int i) {
		while (i /= 2) {
			push_down(i);
			tree[i] = comb(tree[2 * i], tree[2 * i + 1]);
	}}

	void update(int l, int r, U val) {
		l += n, r += n;
		int l0 = l, r0 = r;
		push(l0), push(r0 - 1);
		for (; l < r; l /= 2, r /= 2) {
			if (l&1) apply(l++, val);
			if (r&1) apply(--r, val);
		}
		build(l0), build(r0 - 1);
	}

    void print() {
        for (int i=0; i<n-1; i++) {
            push(i+n);
            debug(tree[i+n][0], tree[i+n][1]);
        }
    }

	// Optional:
	int lower_bound(int l, int r, int x) {
		l += n, r += n;
		push(l), push(r - 1);
		int a[64] = {}, lp = 0, rp = 64;
		for (; l < r; l /= 2, r /= 2) {
			if (l&1) a[lp++] = l++;
			if (r&1) a[--rp] = --r;
		}
        reverse(all(a));
		for (int i : a) if (i != 0) {
            if (tree[i][0] < x) x -= tree[i][0];
            else {
                while (i < n) {
                    push_down(i);
                    if (tree[2 * i + 1][0] < x) x -= tree[2*i+1][0], i = 2 * i;
                    else i = 2 * i + 1;
                }
                return i - n;
            }
		}
		return -1;
	}
};


int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& e : a) cin >> e, e *= 2;
    sort(all(a));

    SegTree seg(n, k);
    int t = 0;
    for (int e : a) {
        t++;
        e = 2*t - e;
        if (e <= 0) continue;

        int l = seg.lower_bound(0, t, e);
        if (l == -1) {
            cout << "impossible\n";
            exit(0);
        }
        seg.update(l, t, -1);
        //seg.print();
    }
    cout << "possible\n";
}
