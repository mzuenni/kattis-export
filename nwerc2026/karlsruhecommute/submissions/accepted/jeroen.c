#include <stdio.h>
#define N 100000
int parent[N];
int train[N*2];
int find(int at) {
    while(at!=parent[at]) {
        parent[at]=parent[parent[at]];
        at=parent[at];
    }
    return at;
}
void unite(int u, int v) {
    u=find(u),v=find(v);
    parent[v]=u;
}
int main() {
    int n,m,k;
    scanf("%d %d %d",&n,&m,&k);
    for(int i=0;i<n;++i) {
        parent[i]=i;
    }
    for(int i=0;i<m;++i) {
        int s;
        scanf("%d",&s);
        for(int i=0;i<s;++i) {
            scanf("%d",train+i);
            train[i]--;
        }
        for(int i=s-2;i>0;--i) {
            train[s++]=train[i];
        }
        for(int i=0;i<s;++i) {
            int j = (i+k)%s;
            unite(train[i],train[j]);
        }
    }
    if(find(0)==find(n-1)) {
        puts("possible");
    } else puts("impossible");
}