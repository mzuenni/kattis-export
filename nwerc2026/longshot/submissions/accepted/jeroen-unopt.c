/*
This solution has complexity O(3^n n)
The constant is ok, and it barely passes.

*/
#pragma GCC optimize("O3")
#include <stdio.h>
typedef long long ll;
int max(int a, int b) {
    return a<b?b:a;
}
double fmax(double a, double b) {
    return a<b?b:a;
}
int min(int a, int b) {
    return a<b?a:b;
}
double fmin(double a, double b) {
    return a<b?a:b;
}
#define N (18)
int s[N];
int sum[1<<N];
int dp[N+1][1<<N];

int main() {
    int n,w,d;
    scanf("%d %d %d",&n,&w,&d);
    for(int i=0;i<n;++i) {
        scanf("%d",s+i);
    }
    {
        ll sum=0;
        for(int i=0;i<n;++i) sum+=s[i];
        if(sum>=w) {
            puts("1");
            return 0;
        }
    }
    sum[0]=0;
    for(int i=1;i<1<<n;++i) {
        for(int j=0;j<n;++j) if(1<<j & i) {
            sum[i]=sum[i^1<<j] + s[j];
            break;
        }
    }
    for(int i=0;i<1<<n;++i) {
        for(int j=0;j<=n;++j) {
            dp[j][i]=-1;
        }
    }
    dp[0][0]=w;
    for(int j=0;j<=n;++j) {
        for(int i=0;i+1<1<<n;++i) {

            if(dp[j][i]>=0) {
                int s = i^((1<<n)-1);
                int k = s;
                while(k>0) { // this inner loop amortizes to 3^n * n
                    int to = i|k;
                    dp[j+1][to]=max(dp[j+1][to],min(dp[j][i],sum[k]));
                    k = (k-1)&s;
                }
            }
        }
    }
    double left = w;
    for(int i=0;i<n;++i) left-=s[i];
    double probbad=1;
    for(int j=1;j<=n;++j) {
        double uncov = fmax(2.*d-dp[j][(1<<n)-1], left/(j+1));
        probbad = fmin(probbad, uncov/(2*d));
    }
    printf("%.15f\n",1.-probbad);
}
/*

3 10 5
2 3 7
*/