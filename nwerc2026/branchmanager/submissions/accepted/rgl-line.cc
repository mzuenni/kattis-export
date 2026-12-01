#include <bits/stdc++.h>
using namespace std;

typedef long double ld;

struct Line{
  ld m,c;

  ld eval(ld x) const {
    return m * x+c;
  }

  bool operator<(Line const &a)const{
    return m!=a.m? m<a.m: c<a.c;
  }
};

inline ld intersect(const Line& l1, const Line& l2) {
  return (l1.c-l2.c)/(l2.m-l1.m);
}

int main() {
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
      static Line f[601];
      int fn=0;

      for (int a=0; a<=k; a++){
        if (best[j][a]){
          f[fn++]={best[j][a], -(ld)a * best[j][a]};
        }
      }
      sort(f,f+fn);

      static Line h[601];
      int hn=0;
      for (int a=0; a<fn; a++){
        if (hn>=1 and h[hn-1].m==f[a].m) --hn;
        while (hn>=2 and
            intersect(h[hn-2],h[hn-1]) >= intersect(h[hn-1],f[a])) --hn;
        h[hn++]=f[a];
      }

      ld offset=basic - best[j][0];
      for (int s=0,ptr=0; s<=k; s++) {
        ld x=s+1;
        while (ptr+1<hn and h[ptr].eval(x)<=h[ptr+1].eval(x)) {
          ptr++;
        }
        best[i][s]=max(best[i][s], h[ptr].eval(x)+offset);
      }
    }
  }

  cout.precision(20);
  cout<<best[0][k]<<endl;
}
