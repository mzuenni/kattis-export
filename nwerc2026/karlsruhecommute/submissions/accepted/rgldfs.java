import java.io.*;
import java.util.*;

public class rgldfs {

  public static void main(String[] args) throws IOException {
    FastScanner sc = new FastScanner();
    int n = sc.nextInt();
    int m = sc.nextInt();
    int k = sc.nextInt();

    final var e = new HashMap<Integer, List<Integer>>();
    for (int i = 0; i < n; i++) {
      e.put(i, new ArrayList<Integer>());
    }
    for (int i = 0; i < m; i++) {
      int s = sc.nextInt();
      int[] v = new int[s * 2 - 1];
      for (int j = 0; j < s; j++) {
        v[s - 1 - j] = sc.nextInt() - 1;
        v[s - 1 + j] = v[s - 1 - j];
      }
      for (int j = 0; j < s * 2 - 2; j++) {
        e.get(v[j]).add(v[(j + k) % (s * 2 - 2)]);
        e.get(v[(j + k) % (s * 2 - 2)]).add(v[j]);
      }
    }

    boolean[] visited = new boolean[n];
    int[] todo = new int[n];
    visited[0] = true;
    for (int i = 0, tn = 1; i < tn; i++) {
      for (int j : e.get(todo[i])) {
        if (!visited[j]) {
          visited[j] = true;
          todo[tn++] = j;
        }
      }
    }

    System.out.println(visited[n-1] ? "possible" : "impossible");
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

    int nextInt() throws IOException {
      return Integer.parseInt(next());
    }
  }
}

