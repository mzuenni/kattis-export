#include <cmath>
#include <iomanip>
#include <iostream>
using namespace std;

int main() {
    double h; cin >> h;
    cout << fixed << setprecision(20) << 2 * sqrt(2*(h-1)/9.81) << '\n';
}
