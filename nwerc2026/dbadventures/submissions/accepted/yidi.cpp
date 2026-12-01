#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using ll = int64_t;
#define all(x) ::begin(x), ::end(x)
#define debug(x...) [](auto&& ...y){ cerr << "["#x"]:"; ((cerr << ' ' << y), ...) << endl; }(x)

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int& e : a) cin >> e, e--;
    for (int& e : b) cin >> e, e--;
    vector<int> inv(n);
    for (int i=0; i<n; i++) inv[b[i]] = i;
    for (int i=0; i<n; i++) b[inv[a[i]]] = i;
    a = b;

    vector<int> diff(n);
    for (int i=0; i<n; i++) diff[(a[i] - i + n) % n]++;
    cout << n - *max_element(all(diff)) << '\n';
}
