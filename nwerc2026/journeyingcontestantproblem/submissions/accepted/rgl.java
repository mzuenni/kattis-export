import java.io.*;
import java.util.*;
import java.util.stream.*;

public class rgl {
  static final long OO = 1L << 60;

  static int centre;
  static int[] group;
  static Set<EdgeKey> violations = new HashSet<>();
  static List<TreeSet<Dist>> distances;

  static List<ArrayList<Edge>> ef, er, vf, vr;
  static long[] df, dr;
  static int[] cf, cr;
  static boolean[] visited;
  static List<Integer> res = new ArrayList<>();

  static void dijkstra(int s, int n, List<ArrayList<Edge>> e, long[] d, int[] c) {
    Arrays.fill(d, OO);
    Arrays.fill(c, 0);
    d[s] = 0;
    var seen = new boolean[n];
    var todo = new PriorityQueue<Dist>();
    todo.add(new Dist(0, s));

    while (!todo.isEmpty()) {
      int x = todo.poll().u;
      if (seen[x]) continue;
      seen[x] = true;

      for (var yw : e.get(x)) {
        if (d[x] + yw.weight < d[yw.to]) {
          d[yw.to] = d[x] + yw.weight;
          c[yw.to] = c[x] + 1;
          todo.add(new Dist(d[yw.to], yw.to));
        }
        if (d[x] + yw.weight == d[yw.to]) {
          c[yw.to] = Math.max(c[yw.to], c[x] + 1);
        }
      }
    }
  }

  static boolean violator(int u, int v, long w) {
    if (u == centre || v == centre) return false;
    return dr[u] + df[v] > w;
  }

  static void putInSet(int x, int g, boolean isCentre) {
    if (group[x] == g) return;
    int oldG = group[x];
    group[x] = g;

    if (g == 0) {
      if (!isCentre) {
        for (var yw : vr.get(x)) violations.remove(new EdgeKey(yw.to, x));
        for (var yw : vf.get(x)) {
          if (group[yw.to] != group[x] && violator(x, yw.to, yw.weight)) {
            violations.add(new EdgeKey(x, yw.to));
          }
        }
      }
      distances.get(0).add(new Dist(dr[x], x));
      if (oldG == 1) distances.get(1).remove(new Dist(df[x], x));
    } else {
      if (!isCentre) {
        for (var yw : vf.get(x)) violations.remove(new EdgeKey(x, yw.to));
        for (var yw : vr.get(x)) {
          if (group[yw.to] != group[x] && violator(yw.to, x, yw.weight)) {
            violations.add(new EdgeKey(yw.to, x));
          }
        }
      }
      distances.get(1).add(new Dist(df[x], x));
      if (oldG == 0) distances.get(0).remove(new Dist(dr[x], x));
    }
  }

  static void explore(int s, int n) {
    if (s != centre) {
      putInSet(s, 0, false);
      assert s == distances.get(0).last().u;
    }

    int t = distances.get(1).isEmpty()
        ? distances.get(0).first().u
        : distances.get(1).last().u;

    if (cr[s] + cf[t] + 1 == n && violations.isEmpty()) {
      res.add(s);
    }

    if (!visited[s]) {
      visited[s] = true;
      for (var iw : er.get(s)) {
        if (!visited[iw.to] && dr[iw.to] == dr[s] + iw.weight && cr[iw.to] == cr[s] + 1) {
          explore(iw.to, n);
        }
      }
    }

    if (s != centre) {
      putInSet(s, 1, false);
    }
  }

  public static void main(String[] args) throws IOException {
    var in = new FastScanner();
    String token = in.next();
    if (token == null) return;
    int n = Integer.parseInt(token);
    int m = in.nextInt();

    ef = Stream.generate(ArrayList<Edge>::new).limit(n).collect(Collectors.toList());
    er = Stream.generate(ArrayList<Edge>::new).limit(n).collect(Collectors.toList());

    for (int i = 0; i < m; i++) {
      int a = in.nextInt() - 1;
      int b = in.nextInt() - 1;
      int c = in.nextInt();
      ef.get(a).add(new Edge(b, c));
      er.get(b).add(new Edge(a, c));
    }

    centre = n / 2;
    df = new long[n]; dr = new long[n];
    cf = new int[n];  cr = new int[n];
    visited = new boolean[n];
    group = new int[n];
    
    distances = List.of(new TreeSet<>(), new TreeSet<>());

    dijkstra(centre, n, ef, df, cf);
    dijkstra(centre, n, er, dr, cr);

    vf = Stream.generate(ArrayList<Edge>::new).limit(n).collect(Collectors.toList());
    vr = Stream.generate(ArrayList<Edge>::new).limit(n).collect(Collectors.toList());

    for (int u = 0; u < n; u++) {
      for (var yw : ef.get(u)) {
        if (violator(u, yw.to, yw.weight)) {
          vf.get(u).add(yw);
          vr.get(yw.to).add(new Edge(u, yw.weight));
        }
      }
    }

    Arrays.fill(group, -1);
    for (int i = n - 1; i >= 0; i--) {
      putInSet(i, 1, false);
    }

    explore(centre, n);

    res.sort(Collections.reverseOrder());
    System.out.println(res.size());
    System.out.println(res.stream()
                .map(x -> String.valueOf(x + 1))
                .collect(Collectors.joining(" ")));
  }

  static record Edge(int to, int weight) {}

  static record EdgeKey(int u, int v) {}

  static record Dist(long d, int u) implements Comparable<Dist> {
    @Override
    public int compareTo(Dist o) {
      if (this.d != o.d) return Long.compare(this.d, o.d);
      return Integer.compare(this.u, o.u);
    }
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

