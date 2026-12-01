import java.math.*;
import java.util.*;

public class PaulBigInteger {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int k = sc.nextInt();

        int[] parent = new int[n];
        for (int i = 1; i < n; i++) {
            parent[i] = sc.nextInt() - 1;
        }

        int[] size = new int[n];
        for (int i = n-1; i >= 0; i--) {
            size[i]++;
            if (i > 0) size[parent[i]] += size[i];
        }

        BigInteger[][] dp = new BigInteger[n][k+1];
        for (int i = 0; i < n; i++) {
            for (int a = 0; a <= k; a++) {
                dp[i][a] = BigInteger.valueOf(size[i]);
            }
        }
        for (int i = n-1; i > 0; i--) {
            int j = parent[i];
            for (int a = 0; a <= k; a++) {
                for (int b = 0; b <= a; b++) {
                    BigInteger cur = BigInteger.valueOf(size[j] - size[i])
                        .add(BigInteger.valueOf(b+1).multiply(dp[i][a-b]));
                    dp[j][a] = dp[j][a].max(cur);
                }
            }
        }
        System.out.println(dp[0][k]);
    }
}
