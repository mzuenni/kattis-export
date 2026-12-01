#include <stdio.h>
typedef long long ll;
int main() {
    ll a,b,x,p;
    scanf("%lld %lld %lld %lld",&a,&b,&x,&p);
    ll need = (p+x-1)/p;
    ll res[2][2] = {};

    if(a==0) {
        res[0][1] = b/2;
    } else if(a==1) {
        res[0][0] = a;
        res[0][1] = (need)/2;
    } else {
        res[0][0] = (a+1)/2;
        res[0][1] = b/2;
        if(res[0][0]+res[0][1]*2<need) {
            res[0][0]--;
            res[0][1]++;
        }
    }
    res[1][0] = a-res[0][0];
    res[1][1] = b-res[0][1];
    printf("%lld %lld\n",res[0][0],res[0][1]);
    printf("%lld %lld\n",res[1][0],res[1][1]);


}