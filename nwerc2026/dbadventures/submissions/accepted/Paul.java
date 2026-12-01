import java.util.*;

public class Paul {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int[] travel = new int[n];
        for (int i = 0; i < n; i++) {
            int p = sc.nextInt();
            travel[p-1] -= i;
        }
        for (int i = 0; i < n; i++) {
            int q = sc.nextInt();
            travel[q-1] += i;
        }
        int[] count = new int[n];
        for (int i = 0; i < n; i++) {
            count[(travel[i]+n) % n]++;
        }

        int res = n;
        for (int i = 0; i < n; i++) {
            res = Math.min(res, n-count[i]);
        }
        System.out.println(res);
    }
}
