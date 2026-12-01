import java.io.*;
import java.util.*;
import java.util.stream.*;

public class rgl {
  public static void main(String[] args) throws IOException {
    var in = new FastScanner();
    int n = in.nextInt();

    int[] a = new int[n];
    for (int i = 0; i < n; i++) a[i] = in.nextInt() - 1;

    int[] b = new int[n];
    for (int i = 0; i < n; i++) b[i] = in.nextInt() - 1;

    int[] c = new int[n];
    for (int i = 0; i < n; i++) c[a[i]] = i;

    int[] win = new int[n];
    for (int i = 0; i < n; i++) win[(c[b[i]] - i + n) % n] += 1;

    int best = n;
    for (int i = 0; i < n; i++) best = Math.min(best, n - win[i]);
    System.out.println(best);
  }

  static class FastScanner {
    private final BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
    private StringTokenizer st;

    String next() {
      while (st == null || !st.hasMoreTokens()) {
        try {
          String line = br.readLine();
          if (line == null) return null;
          st = new StringTokenizer(line);
        } catch (IOException e) {
          return null;
        }
      }
      return st.nextToken();
    }

    int nextInt() {
      return Integer.parseInt(next());
    }
  }
}

