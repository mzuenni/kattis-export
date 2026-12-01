import java.io.*;
import java.util.*;

public class rgl {
  static final long OO = 1L << 60;
  static int n;

  static int[] headEF = new int[210000], nextEF, toEF, weightEF;
  static int[] headER = new int[210000], nextER, toER, weightER;
  static int edgeCountEF, edgeCountER;

  static void addEF(int u, int v, int w) {
    toEF[edgeCountEF] = v; weightEF[edgeCountEF] = w; nextEF[edgeCountEF] = headEF[u]; headEF[u] = edgeCountEF++;
  }
  static void addER(int u, int v, int w) {
    toER[edgeCountER] = v; weightER[edgeCountER] = w; nextER[edgeCountER] = headER[u]; headER[u] = edgeCountER++;
  }

  static int centre;
  static int[] group = new int[210000];
  static long[] df = new long[210000];
  static long[] dr = new long[210000];
  static int[] cf = new int[210000];
  static int[] cr = new int[210000];
  static boolean[] visited = new boolean[210000];
  static ArrayList<Integer> res = new ArrayList<>();

  static class PQNode implements Comparable<PQNode> {
    long d; int u;
    PQNode(long d, int u) { this.d = d; this.u = u; }
    public int compareTo(PQNode o) {
      return Long.compare(this.d, o.d);
    }
  }

  static void dijkstra(int s, int n, int[] head, int[] next, int[] to, int[] weight, long[] d, int[] c) {
    boolean[] seen = new boolean[n];
    Arrays.fill(d, 0, n, OO);
    Arrays.fill(c, 0, n, 0);
    d[s] = 0;
    PriorityQueue<PQNode> todo = new PriorityQueue<>();
    todo.add(new PQNode(0, s));

    while (!todo.isEmpty()) {
      PQNode top = todo.poll();
      int x = top.u;
      if (seen[x]) continue;
      seen[x] = true;

      for (int e = head[x]; e != -1; e = next[e]) {
        int y = to[e];
        int w = weight[e];
        if (d[x] + w < d[y]) {
          d[y] = d[x] + w;
          c[y] = c[x] + 1;
          todo.add(new PQNode(d[y], y));
        }
        if (d[x] + w == d[y]) {
          c[y] = Math.max(c[y], c[x] + 1);
        }
      }
    }
  }

  static class DistPair implements Comparable<DistPair> {
    long dist; int id;
    DistPair(long dist, int id) { this.dist = dist; this.id = id; }
    public int compareTo(DistPair o) {
      if (this.dist != o.dist) return Long.compare(this.dist, o.dist);
      return Integer.compare(this.id, o.id);
    }
  }

  static DistPair[] pairF = new DistPair[210000];
  static DistPair[] pairR = new DistPair[210000];
  @SuppressWarnings("unchecked")
  static TreeSet<DistPair>[] distances = new TreeSet[2];

  static int violationCount = 0;

  static boolean isViolatingEdge(int u, int v, int w) {
    if (u == centre || v == centre) return false;
    return dr[u] + df[v] > w;
  }

  static void putInSet(int x, int g, boolean isCentre) {
    if (group[x] == g) return;
    int oldG = group[x];
    group[x] = g;
    if (g == 0) {
      if (!isCentre && oldG != -1) {
        for (int e = headER[x]; e != -1; e = nextER[e]) {
          int y = toER[e];
          if (group[y] == 0 && isViolatingEdge(y, x, weightER[e])) {
            violationCount--;
          }
        }
        for (int e = headEF[x]; e != -1; e = nextEF[e]) {
          int y = toEF[e];
          if (group[y] == 1 && isViolatingEdge(x, y, weightEF[e])) {
            violationCount++;
          }
        }
      }
      distances[0].add(pairR[x]);
      if (oldG == 1) distances[1].remove(pairF[x]);
    } else {
      if (!isCentre && oldG != -1) {
        for (int e = headEF[x]; e != -1; e = nextEF[e]) {
          int y = toEF[e];
          if (group[y] == 1 && isViolatingEdge(x, y, weightEF[e])) {
            violationCount--;
          }
        }
        for (int e = headER[x]; e != -1; e = nextER[e]) {
          int y = toER[e];
          if (group[y] == 0 && isViolatingEdge(y, x, weightER[e])) {
            violationCount++;
          }
        }
      }
      distances[1].add(pairF[x]);
      if (oldG == 0) distances[0].remove(pairR[x]);
    }
  }

  static int[] stackNode = new int[210000];
  static int[] stackEdge = new int[210000];

  static void explore(int root) {
    int top = 0;
    stackNode[0] = root;
    if (root != centre) {
      putInSet(root, 0, false);
    }
    int t = distances[1].isEmpty() 
      ? distances[0].first().id 
      : distances[1].last().id;

    if (cr[root] + cf[t] + 1 == n && violationCount == 0) {
      res.add(root);
    }
    if (!visited[root]) {
      visited[root] = true;
      stackEdge[0] = headER[root];
    } else {
      stackEdge[0] = -1;
    }

    while (top >= 0) {
      int s = stackNode[top];
      int e = stackEdge[top];

      while (e != -1 && !(dr[toER[e]] == dr[s] + weightER[e] && cr[toER[e]] == cr[s] + 1)) {
        e = nextER[e];
      }

      if (e != -1) {
        stackEdge[top] = nextER[e];
        int y = toER[e];
        top++;
        stackNode[top] = y;

        if (y != centre) {
          putInSet(y, 0, false);
        }
        t = distances[1].isEmpty() 
          ? distances[0].first().id 
          : distances[1].last().id;

        if (cr[y] + cf[t] + 1 == n && violationCount == 0) {
          res.add(y);
        }
        if (!visited[y]) {
          visited[y] = true;
          stackEdge[top] = headER[y];
        } else {
          stackEdge[top] = -1;
        }
      } else {
        if (s != centre) {
          putInSet(s, 1, false);
        }
        top--;
      }
    }
  }

  public static void main(String[] args) throws IOException {
    FastScanner fs = new FastScanner();
    String nStr = fs.next();
    if (nStr == null) return;
    n = Integer.parseInt(nStr);
    int m = fs.nextInt();

    nextEF = new int[m + 5]; toEF = new int[m + 5]; weightEF = new int[m + 5];
    nextER = new int[m + 5]; toER = new int[m + 5]; weightER = new int[m + 5];

    Arrays.fill(headEF, -1);
    Arrays.fill(headER, -1);

    for (int i = 0; i < m; i++) {
      int a = fs.nextInt() - 1;
      int b = fs.nextInt() - 1;
      int c = fs.nextInt();
      addEF(a, b, c);
      addER(b, a, c);
    }

    centre = n / 2;
    dijkstra(centre, n, headEF, nextEF, toEF, weightEF, df, cf);
    dijkstra(centre, n, headER, nextER, toER, weightER, dr, cr);

    distances[0] = new TreeSet<>();
    distances[1] = new TreeSet<>();
    for (int i = 0; i < n; i++) {
      pairF[i] = new DistPair(df[i], i);
      pairR[i] = new DistPair(dr[i], i);
    }

    Arrays.fill(group, 0, n, -1);
    for (int i = n - 1; i >= 0; i--) {
      putInSet(i, 1, false);
    }

    explore(centre);

    StringBuilder sb = new StringBuilder();
    sb.append(res.size()).append("\n");
    for (int i = 0; i < res.size(); i++) {
      sb.append(res.get(i) + 1).append(i + 1 == res.size() ? "" : " ");
    }
    System.out.println(sb);
  }

  private static class FastScanner {
    BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
    StringTokenizer st;
    String next() throws IOException {
      while (st == null || !st.hasMoreTokens()) {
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
