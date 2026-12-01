import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

/** Direct port of {@code rgl.cc} to java. */
public class rgl {

  record State(int full, int partial) implements Comparable<State> {
    @Override
    public int compareTo(State other) {
      if (this.full != other.full) {
        return Integer.compare(this.full, other.full);
      }
      return Integer.compare(this.partial, other.partial);
    }
  }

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
    State nilState = new State(0, 0);

    double lo = 0.0;
    double hi = w;

    for (int iter = 70; iter > 0; iter--) {
      double mid = (lo + hi) / 2.0;

      for (int i = 0; i < states; i++) {
        dp[i] = nilState;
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
            
            // Lexicographical check before replacing with a new record instance
            if (nextFull > nextDP.full() || 
               (nextFull == nextDP.full() && nextPartial > nextDP.partial())) {
              dp[nextState] = new State(nextFull, nextPartial);
            }
          }
        }
      }

      State finalState = dp[states - 1];
      double doubleD = (double) d;
      
      if (finalState.full() > 0 && 
        finalState.full() * (doubleD * 2.0 - mid) + (doubleD * 2.0 - mid) + ss >= w) {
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

