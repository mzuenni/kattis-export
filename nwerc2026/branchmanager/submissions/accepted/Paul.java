import java.util.*;

public class Paul {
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

        double[][] dp = new double[n][k+1];
        for (int i = n-1; i > 0; i--) {
            dp[i][0] = size[i];
            int j = parent[i];
            for (int a = 0; a <= k; a++) {
                for (int b = 0; b <= a; b++) {
                    double cur = size[j] - size[i] + (b+1) * dp[i][a-b];
                    dp[j][a] = Math.max(dp[j][a], cur);
                }
            }
        }
        System.out.println(dp[0][k]);
    }
}
