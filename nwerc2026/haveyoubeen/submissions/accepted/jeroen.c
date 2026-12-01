#include <stdio.h>
#include <string.h>
#define N 200001
char s[N];
char nwerc[] = "NWERC";

char got[N];
int main() {
    scanf("%s",s);
    int n = strlen(s);
    for(int i=0;i<n;++i) {
        int j=0;
        while(nwerc[j]!=s[i]) ++j;
        got[i-j]=1;
    }
    int ans=0;
    for(int i=0;i<n;++i) ans+=got[i];
    printf("%d\n",ans);
}
