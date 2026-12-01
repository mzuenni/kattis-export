#include <algorithm>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<string> t(k);
    for (string &s: t) cin >> s;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        int l; cin >> l;
        while (l--) {
            string s; cin >> s;
            for (int j = 0; j < k; j++) {
                if (t[j] == s) a[i] |= 1 << (k-1-j);
            }
        }
    }

    k = (k+1)/2;

    vector win(1 << k, vector<double>(1 << k));
    for (int x = 0; x < (1 << k); x++) {
        for (int y = 0; y < (1 << k); y++) {
            double p = 1;
            for (int i = k-1; i >= 0; i--) {
                if ((x^y) & (1 << i)) {
                    p /= 2;
                    if (x & (1 << i)) win[x][y] += p;
                }
            }
        }
    }

    vector res(2, vector<double>(n));
    for (int t = 0; t < 2; t++) {
        for (int x = 0; x < (1 << k); x++) {
            int c = 0;
            vector<double> dp(1 << k);
            for (int i = 0; i < n; i++) {
                int y = a[i] >> k;
                double w = win[y][x], l = win[x][y], d = 1-w-l;
                res[t][i] += w*c + d*dp[a[i] % (1 << k)];
                if (y == x) {
                    c++;
                    for (int z = 0; z < (1 << k); z++) {
                        dp[z] += win[z][a[i] % (1 << k)];
                    }
                }
            }
        }

        reverse(begin(a), end(a));
        for (int &x: a) x ^= ((1 << (2*k)) - 1);
    }

    cout << fixed << setprecision(20);
    for (int i = 0; i < n; i++) {
        cout << (i+1 - res[0][i] + res[1][n-1-i]) << " \n"[i+1==n];
    }
}
