import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class rgl_dp_no_tiebreak {

  record State(int full, int partial) {}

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
    State[] dp = new State[states];
    State unvisited = new State(-1, 0);
    State startState = new State(0, 0);

    double lo = 0.0;
    double hi = w;

    for (int iter = 70; iter > 0; iter--) {
      double mid = (lo + hi) / 2.0;

      dp[0] = startState;
      for (int i = 1; i < states; i++) {
        dp[i] = unvisited;
      }

      for (int have = 0; have < states; have++) {
        State current = dp[have];
        for (int i = 0; i < n; i++) {
          int j = 1 << i;
          if ((have & j) == 0) {
            long tot = current.partial() + s[i];
            int nextFull = current.full() + (tot >= mid ? 1 : 0);
            int nextPartial = (tot >= mid ? 0 : (int) tot);

            int nextState = have | j;
            State nextDP = dp[nextState];

            // Bug: only checks nextFull > nextDP.full(), ignoring larger nextPartial on ties.
            if (nextFull > nextDP.full()) {
              dp[nextState] = new State(nextFull, nextPartial);
            }
          }
        }
      }

      State finalState = dp[states - 1];
      double doubleD = (double) d;

      if (finalState.full() > 0
          && finalState.full() * (doubleD * 2.0 - mid) + (doubleD * 2.0 - mid) + ss >= w) {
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
