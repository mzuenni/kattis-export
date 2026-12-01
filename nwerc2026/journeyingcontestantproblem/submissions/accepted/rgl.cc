#include <algorithm>
#include <cassert>
#include <cstring>
#include <functional>
#include <iostream>
#include <queue>
#include <set>
#include <utility>
#include <vector>

using namespace std;

constexpr long long oo = (1LL<<60);

int centre;

int group[200000];
set<pair<int,int>> violations;
set<pair<long long,int>> distances[2];
vector<pair<int,int>> ef[200000];
vector<pair<int,int>> er[200000];
vector<pair<int,int>> vf[200000];
vector<pair<int,int>> vr[200000];

long long df[200000],dr[200000];
int cf[200000],cr[200000];
bool visited[200000];
vector<int> res;

void dijkstra(int s,int n,vector<pair<int,int>> e[],long long d[],int c[]){
  vector<bool> seen(n);
  for (int i=n; i--;){
    d[i]=oo;
    c[i]=0;
  }
  d[s]=0;
  priority_queue<pair<long long,int>,
                 vector<pair<long long,int>>,
                 greater<pair<long long,int>>> todo;
  todo.push({d[s],s});
  while (not todo.empty()){
    int x=todo.top().second; todo.pop();
    if (seen[x]) continue;
    seen[x]=true;
    for (auto yw: e[x]){
      if (d[x]+yw.second<d[yw.first]){
        d[yw.first]=d[x]+yw.second;
        c[yw.first]=c[x]+1;
        todo.push({d[yw.first],yw.first});
      }
      if (d[x]+yw.second==d[yw.first]){
        c[yw.first]=max(c[yw.first],c[x]+1);
      }
    }
  }
}

bool violator(int u,int v,int w){
  if (u==centre or v==centre) return false;
  return dr[u]+df[v]>w;
}

void put_in_set(int x,int g,bool is_centre=false){
  if (group[x]==g) return;
  int old_g=group[x];
  group[x]=g;
  if (g==0){
    if (not is_centre){
      for (auto yw: vr[x]) violations.erase({yw.first,x});
      for (auto yw: vf[x])
        if (group[yw.first]!=group[x] and violator(x,yw.first,yw.second)){
          violations.insert({x,yw.first});
        }
    }
    distances[0].insert({dr[x],x});
    if (old_g==1) distances[1].erase({df[x],x});
  }else{
    if (not is_centre){
      for (auto yw: vf[x]) violations.erase({x,yw.first});
      for (auto yw: vr[x])
        if (group[yw.first]!=group[x] and violator(yw.first,x,yw.second)){
          violations.insert({yw.first,x});
        }
    }
    distances[1].insert({df[x],x});
    if (old_g==0) distances[0].erase({dr[x],x});
  }
}

void explore(int s,int n){
  if (s!=centre){
    put_in_set(s,0);
    assert(s==distances[0].rbegin()->second);
  }
  int t=(distances[1].empty()
      ? distances[0].begin()->second
      : distances[1].rbegin()->second);

  if (cr[s]+cf[t]+1==n and violations.empty()){
    res.push_back(s);
  }
  if (not visited[s]){
    visited[s]=true;
    for (auto iw: er[s]){
      if (not visited[iw.first]
          and dr[iw.first]==dr[s]+iw.second
          and cr[iw.first]==cr[s]+1){
        explore(iw.first,n);
      }
    }
  }
  if (s!=centre){
    put_in_set(s,1);
  }
}

int main(){
  cin.tie(0)->sync_with_stdio(0);
  int n,m; if (not (cin>>n>>m)) return 0;
  for (int i=m; i--;){
    int a,b,c; cin>>a>>b>>c; --a,--b;
    ef[a].emplace_back(b,c);
    er[b].emplace_back(a,c);
  }
  centre=(n/2);
  dijkstra(centre,n,ef,df,cf);
  dijkstra(centre,n,er,dr,cr);
  for (int u=n; u--;)
    for (auto yw: ef[u])
      if (violator(u,yw.first,yw.second))
        vr[yw.first].emplace_back(u,yw.second),
        vf[u].push_back(yw);
  memset(group,-1,sizeof(group));
  for (int i=n; i--;){
    put_in_set(i,1);
  }
  explore(centre,n);

  sort(res.rbegin(),res.rend());
  cout<<res.size()<<endl;
  for (int i=0; i<res.size(); i++){
    cout<<res[i]+1<<(i+1==res.size()?'\n':' ');
  }
}

