#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
int main() {
  int n;
  cin >> n;
  vector<int> p(n + 1), c(n);
  for (int i = 0, x; i < n; i++) {
    cin >> x;
    p[x] = i;
  }
  for (int i = 0, x; i < n; i++) {
    cin >> x;
    c[(i - p[x] + n) % n]++;
  }
  cout << n - *max_element(c.begin(), c.end());
}
