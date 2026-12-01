#include <iostream>

#define f(i, s, k, l) for (int i = s; i < k; i += l)
#define for0(i, k) f(i, 0, k, 1)

#define pl pair<long long, long long>
#define pb push_back
#define vl vector<long long>
#define vi vector<int>
#define sz(x) (ll)(x).size()

using namespace std;
using ll = long long;
using ld = long double;

ll a, b;
void ans(ll f, ll s) {
    cout << f << " " << s << " " << a - f << " " << b - s << endl;
    exit(0);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    ll x, p;
    cin >> a >> b >> x >> p;
    if (a == 0) ans(a, b / 2);
    if (a == 1) {
        ll snd = (x - p + (2 * p - 1)) / (2 * p);
        ans(1, snd);
    }
    ll fst = a / 2;
    ll snd = b / 2;
    if (fst * p + snd * (2 * p) >= x) ans(fst, snd);
    if (b % 2 == 1 && a % 2 == 0) {
        fst--;
        snd++;
    } else fst++;
    ans(fst, snd);
}
