import java.io.*;
import java.util.*;

public class rgl {
  public static void main(String[] args) {
    System.out.println(solve(new Scanner(System.in)) ? "possible" : "impossible");
  }

  public static boolean solve(Scanner sc) {
    final int n = sc.nextInt();
    final long k = sc.nextLong();

    int[] v = new int[n];
    for (int i = 0; i < n; i++) {
      v[i] = sc.nextInt();
    }
    Arrays.sort(v);

    long[] require = new long[n+2];
    for (int i = 1; i <= n; i++){
      int fridays=Math.max(0, (i-v[i-1])*2);
      if (fridays > i) return false;
      require[i-fridays+1]++;
      require[i+1]--;
    }

    for (int i = 0; i <= n; i++){
      require[i+1] += require[i];
    }

    long total = 0;
    for (int i = 1; i <= n; i++){
      total += require[i];
      if (total>i*k) return false;
    }

    return true;
  }
}
