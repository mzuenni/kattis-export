import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class rgl {

  public static void main(String[] args) throws IOException {
    FastScanner sc = new FastScanner();
    int n = sc.nextInt();
    int m = sc.nextInt();
    int k = sc.nextInt();

    UnionStation[] t = new UnionStation[n];
    for (int i = 0; i < n; i++) {
      t[i] = new UnionStation();
    }

    for (int i = 0; i < m; i++) {
      int s = sc.nextInt();
      int[] v = new int[s * 2 - 1];
      for (int j = 0; j < s; j++) {
        v[s - 1 - j] = sc.nextInt() - 1;
        v[s - 1 + j] = v[s - 1 - j];
      }
      for (int j = 0; j < s * 2 - 2; j++) {
        UnionStation.merge(t[v[j]], t[v[(j + k) % (s * 2 - 2)]]);
      }
    }

    System.out.println(t[0].find() == t[n-1].find() ? "possible" : "impossible");
  }

  /**
   *     🚉
   * ‗‗‗‗‗‗‗🚂‗‗‗‗‗‗
   */
  private static class UnionStation {
    int rank = 0;
    UnionStation p = null;

    public UnionStation find() {
      if (p == null) {
        return this;
      }
      return (p = p.find());
    }

    public static UnionStation merge(UnionStation a, UnionStation b) {
      a = a.find();
      b = b.find();
      if (a == b) {
        return a;
      } else if (a.rank < b.rank) {
        a.p = b;
        b.rank++;
        return a.find();
      } else {
        b.p = a;
        a.rank++;
        return b.find();
      }
    }
  }

  private static class FastScanner {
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

