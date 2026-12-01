#include <bits/stdc++.h>
using namespace std;

typedef long double ld;

int main(){
  int n,k; cin>>n>>k;
  vector<int> p(n);
  vector<vector<int>> c(n);
  for (int i=1; i<n; i++){
    cin>>p[i]; --p[i]; c[p[i]].push_back(i);
  }

  static ld best[601][601];
  for (int i=n; i--;){
    ld basic=1.L;
    for (int j: c[i]){
      basic+=best[j][0];
    }
    best[i][0]=basic;

    for (int j: c[i]){
      for (int a=0; a<=k; a++){
        for (int b=0; a+b<=k; b++){
          best[i][a+b]=max(best[i][a+b],best[j][a]*(b+1)+(basic-best[j][0]));
        }
      }
    }
  }

  cout.precision(20);
  cout<<best[0][k]<<endl;
}
