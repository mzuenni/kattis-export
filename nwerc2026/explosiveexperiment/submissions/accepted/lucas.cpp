#include <algorithm>
#include <iostream>

using namespace std;
using ll = long long;

int main(){
	ll a, b, x, p;
	cin >> a >> b >> x >> p;
	x = (x+p-1)/p;
	ll u = 0, v = 0;
	if(a == 0){
		v = b/2;
	}
	else if(a % 2 == 1){
		u = (a+1)/2, v = max(0ll, (x-u+1)/2);
	}
	else{
		u = a/2;
		if(u + 2*(b/2) < x) u++;
		v = max(0ll, (x-u+1)/2);
	}
	cout << u << " " << v << "\n" << a-u << " " << b-v << "\n";
}
