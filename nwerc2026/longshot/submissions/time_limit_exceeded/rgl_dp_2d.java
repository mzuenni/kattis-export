import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.Arrays;
import java.util.StringTokenizer;

public class rgl_dp_2d {

  public static void main(String[] args) throws IOException {
    FastScanner sc = new FastScanner();

    if (!sc.hasNext()) return;
    int n = sc.nextInt();
    int w = sc.nextInt();
    int d = sc.nextInt();

    int[] s = new int[n];
    long ss = 0;
    for (int i = 0; i < n; i++) {
      s[i] = sc.nextInt();
      ss += s[i];
    }

    // Easy mode: more people than pitch.
    if (ss >= w) {
      System.out.println("1");
      return;
    }

    int states = 1 << n;
    long[][] dp = new long[states][n + 1];

    double lo = 0.0;
    double hi = w;

    for (int iter = 100; iter > 0; iter--) {
      double mid = (lo + hi) / 2.0;

      for (int have = 0; have < states; have++) {
        Arrays.fill(dp[have], -1L);
      }
      dp[0][0] = 0L;

      for (int have = 0; have < states; have++) {
        for (int full = 0; full <= n; full++) {
          long partial = dp[have][full];
          if (partial < 0) continue;
          for (int i = 0; i < n; i++) {
            int j = 1 << i;
            if ((have & j) == 0) {
              long tot = partial + s[i];
              int nextState = have | j;
              if (tot > dp[nextState][full]) {
                dp[nextState][full] = tot;
              }
              if (tot >= mid && 0L > dp[nextState][full + 1]) {
                dp[nextState][full + 1] = 0L;
              }
            }
          }
        }
      }

      int bestFull = 0;
      for (int full = n; full >= 1; full--) {
        if (dp[states - 1][full] >= 0) {
          bestFull = full;
          break;
        }
      }

      double doubleD = (double) d;
      if (bestFull > 0
          && bestFull * (doubleD * 2.0 - mid) + (doubleD * 2.0 - mid) + ss >= w) {
        lo = mid;
      } else {
        hi = mid;
      }
    }

    System.out.printf("%.8f\n", hi / (d * 2.0));
  }

  static class FastScanner {
    BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
    StringTokenizer st = new StringTokenizer("");

    String next() throws IOException {
      while (!st.hasMoreTokens()) {
        String line = br.readLine();
        if (line == null) return null;
        st = new StringTokenizer(line);
      }
      return st.nextToken();
    }

    boolean hasNext() throws IOException {
      while (!st.hasMoreTokens()) {
        String line = br.readLine();
        if (line == null) return false;
        st = new StringTokenizer(line);
      }
      return true;
    }

    int nextInt() throws IOException {
      return Integer.parseInt(next());
    }
  }
}
