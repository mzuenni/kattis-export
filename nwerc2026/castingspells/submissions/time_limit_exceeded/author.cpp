#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <numeric>
#include <inttypes.h>

using namespace std;

// I'm sure this can be made both much shorter and much faster...

int prefix(int a) {
	return a >> 10;
}

int suffix(int a) {
	return a % (1 << 10);
}

bool test(int a, int i) {
	return ((a >> i) & 1) == 1;
}

struct Mat {
	int64_t a00, a01, a10, a11;

	Mat() : a00(0), a01(0), a10(0), a11(0) {}

	Mat(int64_t a, int64_t b, int64_t c, int64_t d)
		: a00(a), a01(b), a10(c), a11(d) {}
};

Mat mul(const Mat &l, const Mat &r) {
	return Mat(
		l.a00 * r.a00 + l.a01 * r.a10,
		l.a00 * r.a01 + l.a01 * r.a11,
		l.a10 * r.a00 + l.a11 * r.a10,
		l.a10 * r.a01 + l.a11 * r.a11
	);
}

Mat solvep[1024][1024];

Mat solve10(int x, int y) {
	if (solvep[x][y].a11 != 0) {
		return solvep[x][y];
	}
	Mat ans = Mat(1, 0, 0, 1);
	for (int k = 9; k >= 0; --k) {
		Mat next = Mat { 2, 0, 0, 1 };
		if (test(x, k) == test(y, k)) {
			next.a11 = 2;
		} else if (test(y, k)) {
			next.a01 = 1;
		}
		ans = mul(next, ans);
	}
	solvep[x][y] = ans;
	return ans;
}

pair<int64_t, uint64_t> solveInit(int x, int y) {
	Mat ans = solve10(x, y);
	return make_pair(ans.a01, ans.a11);
}

struct SingleSuffix {
	int j;
	int64_t p1, q1, p2, q2;
};

bool operator<(const SingleSuffix &fst, const SingleSuffix &snd) {
	return fst.j < snd.j;
}

struct SuffixData {
	vector<SingleSuffix> suffixes;
	vector<int64_t> prefix_p;
	vector<int64_t> prefix_q;
	vector<int64_t> suffix_p;
	vector<int64_t> suffix_q;

	void precompute() {
		int nums = (int)suffixes.size();

		prefix_p = vector<int64_t>(nums);
		prefix_q = vector<int64_t>(nums);
		suffix_p = vector<int64_t>(nums);
		suffix_q = vector<int64_t>(nums);

		for (int i = 0; i < nums; ++i) {
			if (i > 0) {
				prefix_p[i] = prefix_p[i - 1];
				prefix_q[i] = prefix_q[i - 1];
			}

			prefix_p[i] += suffixes[i].p1;
			prefix_q[i] += suffixes[i].q1;
		}

		for (int i = nums - 1; i >= 0; --i) {
			if (i < nums - 1) {
				suffix_p[i] = suffix_p[i + 1];
				suffix_q[i] = suffix_q[i + 1];
			}

			suffix_p[i] += suffixes[i].p2;
			suffix_q[i] += suffixes[i].q2;
		}
	}

	pair<int64_t, int64_t> prefixSum(int i) const {
		auto lower = lower_bound(suffixes.begin(), suffixes.end(), SingleSuffix { i, 0, 0, 0, 0 });
		if (lower == suffixes.begin()) {
			return make_pair(0, 0);
		} else {
			int dist = (int)distance(suffixes.begin(), lower);
			return make_pair(prefix_p[dist - 1], prefix_q[dist - 1]);
		}
	}

	pair<int64_t, int64_t> suffixSum(int i) const {
		auto upper = upper_bound(suffixes.begin(), suffixes.end(), SingleSuffix { i, 0, 0, 0, 0 });
		if (upper == suffixes.end()) {
			return make_pair(0, 0);
		} else {
			int dist = (int)distance(suffixes.begin(), upper);
			return make_pair(suffix_p[dist], suffix_q[dist]);
		}
	}
	
	SuffixData() : suffixes(), prefix_p(), prefix_q(), suffix_p(), suffix_q() {
	}
};

int64_t contribution(const Mat &m, const pair<int64_t, int64_t> &sum) {
	return m.a00 * sum.first + m.a01 * sum.second + m.a10 * sum.first + m.a11 * sum.second;
}

int main() {
	int n, s;
	cin >> n >> s;

	map<string, int> idxs;
	for (int i = 0; i < s; ++i) {
		string name;
		cin >> name;
		idxs[name] = i;
	}

	vector<int> x(n);
	for (int i = 0; i < n; ++i) {
		int si;
		cin >> si;
		x[i] = (1 << 20) - 1;
		for (int j = 0; j < si; ++j) {
			string name;
			cin >> name;

			x[i] ^= 1 << (20 - idxs[name] - 1);
		}
	}

	map<int, vector<int>> prefixMap;
	for (int i = 0; i < n; ++i) {
		prefixMap[prefix(x[i])].push_back(i);
	}

	vector<int64_t> ans(n);

	for (int i = 0; i < n; ++i) {
		ans[i] = (1ll << 20) * (n - i - 1);
	}

	for (const auto &pref : prefixMap) {
		map<int, SuffixData> suffixMap;
		for (int j = 0; j < n; ++j) {
			pair<int64_t, int64_t> init1 = solveInit(prefix(x[j]), pref.first);
			pair<int64_t, int64_t> init2 = solveInit(pref.first, prefix(x[j]));

			suffixMap[suffix(x[j])].suffixes.push_back(
				SingleSuffix { j, init1.first, init1.second, init2.first, init2.second });
		}

		for (auto &suff : suffixMap) {
			suff.second.precompute();
		}

		for (const int &i : pref.second) {

			for (const auto &suff : suffixMap) {
				Mat m1 = solve10(suff.first, suffix(x[i]));
				Mat m2 = solve10(suffix(x[i]), suff.first);

				pair<int64_t, int64_t> prefixSum = suff.second.prefixSum(i);
				pair<int64_t, int64_t> suffixSum = suff.second.suffixSum(i);

				ans[i] += contribution(m1, prefixSum);
				ans[i] -= contribution(m2, suffixSum);
			}
		}
	}

	for (int i = 0; i < n; ++i) {
		cout << setprecision(18) << 1.0 + ((long double)ans[i]) / (1ll << 20);
		if (i < n - 1) {
			cout << " ";
		}
	}
	cout << endl;
}
