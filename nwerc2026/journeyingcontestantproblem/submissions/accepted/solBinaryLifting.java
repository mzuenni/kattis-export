import java.io.*;
import java.util.*;
import java.util.stream.*;

public class solBinaryLifting {

  private static <T> List<List<T>> createAdjList(int n) {
    return IntStream.range(0, n)
        .<List<T>>mapToObj(i -> new ArrayList<>())
        .collect(Collectors.toCollection(ArrayList::new));
  }

  private static long[] dijkstra(List<List<Edge>> graph, int start) {
    int n = graph.size();
    long[] dist = new long[n];
    Arrays.fill(dist, (1L << 60L));
    dist[start] = 0;

    PriorityQueue<State> pq = new PriorityQueue<>();
    pq.add(new State(0, start));

    while (!pq.isEmpty()) {
      State cur = pq.poll();
      if (cur.d() != dist[cur.u()]) continue;

      for (Edge e : graph.get(cur.u())) {
        long nd = cur.d() + e.w();
        if (nd < dist[e.to()]) {
          dist[e.to()] = nd;
          pq.add(new State(nd, e.to()));
        }
      }
    }
    return dist;
  }

  private static ChainTreeResult chainTree(List<List<Edge>> graph, long[] dist) {
    int n = graph.size();
    int levels = Math.max(1, 32 - Integer.numberOfLeadingZeros(n));
    int[][] up = new int[levels][n];
    int[] depth = new int[n];
    Arrays.fill(depth, -1);
    depth[0] = 0;

    List<List<Integer>> children = createAdjList(n);

    int[] order = IntStream.range(1, n)
        .boxed()
        .sorted(Comparator.comparingLong(u -> dist[u]))
        .mapToInt(Integer::intValue)
        .toArray();

    List<Integer> dependencies = new ArrayList<>();
    for (int u : order) {
      if (dist[u] >= (1L << 60L)) continue;

      dependencies.clear();
      for (Edge e : graph.get(u)) {
        if (dist[e.to()] < (1L << 60L) && dist[u] == e.w() + dist[e.to()]) {
          dependencies.add(e.to());
        }
      }

      if (dependencies.isEmpty()) continue;

      boolean hasUnvisited = false;
      for (int v : dependencies) {
        if (depth[v] < 0) {
          hasUnvisited = true;
          break;
        }
      }
      if (hasUnvisited) continue;

      int parent = dependencies.get(0);
      for (int v : dependencies) {
        if (depth[v] > depth[parent]) {
          parent = v;
        }
      }

      boolean good = true;
      for (int v : dependencies) {
        int x = parent;
        int difference = depth[x] - depth[v];
        while (difference > 0) {
          int bit = Integer.numberOfTrailingZeros(difference);
          x = up[bit][x];
          difference &= difference - 1;
        }
        if (x != v) {
          good = false;
          break;
        }
      }

      if (!good) continue;

      depth[u] = depth[parent] + 1;
      up[0][u] = parent;
      for (int j = 1; j < levels; j++) {
        up[j][u] = up[j - 1][up[j - 1][u]];
      }
      children.get(parent).add(u);
    }

    return new ChainTreeResult(children, depth);
  }

  public static void main(String[] args) {
    FastScanner scanner = new FastScanner(System.in);
    PrintWriter out = new PrintWriter(new BufferedOutputStream(System.out));

    int n = scanner.nextInt();
    int m = scanner.nextInt();
    if (n <= 0) {
      out.flush();
      return;
    }

    List<List<Edge>> graph = createAdjList(n);
    List<List<Edge>> reverse = createAdjList(n);

    for (int i = 0; i < m; i++) {
      int u = scanner.nextInt() - 1;
      int v = scanner.nextInt() - 1;
      long w = scanner.nextLong();
      graph.get(u).add(new Edge(v, w));
      reverse.get(v).add(new Edge(u, w));
    }

    long[] toRoot = dijkstra(reverse, 0);
    long[] fromRoot = dijkstra(graph, 0);

    ChainTreeResult prefixResult = chainTree(graph, toRoot);
    List<List<Integer>> prefixTree = prefixResult.children();
    int[] prefixDepth = prefixResult.depth();

    ChainTreeResult suffixResult = chainTree(reverse, fromRoot);
    List<List<Integer>> suffixTree = suffixResult.children();
    int[] suffixDepth = suffixResult.depth();

    int[] tin = new int[n];
    int[] tout = new int[n];
    Arrays.fill(tin, -1);
    Arrays.fill(tout, -1);
    int timer = 0;

    int[] stack = new int[2 * n + 10];
    int top = 0;
    stack[top++] = 0;

    while (top > 0) {
      int u = stack[--top];
      if (u < 0) {
        tout[~u] = timer;
      } else {
        tin[u] = timer++;
        stack[top++] = ~u;
        List<Integer> ch = suffixTree.get(u);
        for (int i = ch.size() - 1; i >= 0; i--) {
          stack[top++] = ch.get(i);
        }
      }
    }

    List<List<Integer>> badOut = createAdjList(n);
    List<List<Integer>> badIn = createAdjList(n);

    for (int u = 1; u < n; u++) {
      for (Edge e : graph.get(u)) {
        int v = e.to();
        long w = e.w();
        if (v != 0 && (toRoot[u] >= (1L << 60L) || fromRoot[v] >= (1L << 60L) || toRoot[u] + fromRoot[v] > w)) {
          badOut.get(u).add(v);
          badIn.get(v).add(u);
        }
      }
    }

    graph = null;
    reverse = null;
    suffixTree = null;
    toRoot = null;
    fromRoot = null;

    boolean[] prefix = new boolean[n];
    prefix[0] = true;

    int invalid = (int) IntStream.range(1, n)
        .filter(u -> suffixDepth[u] < 0)
        .count();

    PriorityQueue<Item> deepest = new PriorityQueue<>();
    PriorityQueue<Item> latest = new PriorityQueue<>();
    PriorityQueue<Item> earliestEnd = new PriorityQueue<>();

    IntStream.range(1, n)
        .filter(u -> suffixDepth[u] >= 0)
        .forEach(u -> {
          deepest.add(new Item(-suffixDepth[u], u));
          latest.add(new Item(-tin[u], u));
          earliestEnd.add(new Item(tout[u], u));
        });

    int crossing = 0;
    List<Integer> answer = new ArrayList<>();

    top = 0;
    stack[top++] = 0;

    while (top > 0) {
      int code = stack[--top];
      if (code < 0) {
        int u = ~code;
        for (int v : badOut.get(u)) {
          if (!prefix[v]) crossing--;
        }
        for (int v : badIn.get(u)) {
          if (prefix[v]) crossing++;
        }
        prefix[u] = false;

        if (suffixDepth[u] < 0) {
          invalid++;
        } else {
          deepest.add(new Item(-suffixDepth[u], u));
          latest.add(new Item(-tin[u], u));
          earliestEnd.add(new Item(tout[u], u));
        }
        continue;
      }

      int u = code;
      if (u != 0) {
        prefix[u] = true;
        if (suffixDepth[u] < 0) {
          invalid--;
        }
        for (int v : badOut.get(u)) {
          if (!prefix[v]) crossing++;
        }
        for (int v : badIn.get(u)) {
          if (prefix[v]) crossing--;
        }
      }

      if (invalid == 0 && crossing == 0) {
        int remaining = n - 1 - prefixDepth[u];
        boolean good = (remaining == 0);
        if (remaining > 0) {
          while (!deepest.isEmpty() && prefix[deepest.peek().u()]) {
            deepest.poll();
          }
          while (!latest.isEmpty() && prefix[latest.peek().u()]) {
            latest.poll();
          }
          while (!earliestEnd.isEmpty() && prefix[earliestEnd.peek().u()]) {
            earliestEnd.poll();
          }

          int t = deepest.peek().u();
          good = (suffixDepth[t] == remaining &&
              -latest.peek().key() == tin[t] &&
              earliestEnd.peek().key() > tin[t]);
        }
        if (good) {
          answer.add(u + 1);
        }
      }

      if (u != 0) {
        stack[top++] = ~u;
      }
      List<Integer> ch = prefixTree.get(u);
      for (int i = ch.size() - 1; i >= 0; i--) {
        stack[top++] = ch.get(i);
      }
    }

    out.println(answer.size());
    out.println(answer.stream().map(String::valueOf).collect(Collectors.joining(" ")));
    out.flush();
  }

  record Edge(int to, long w) {}

  record State(long d, int u) implements Comparable<State> {
    @Override
    public int compareTo(State o) {
      return Long.compare(this.d, o.d);
    }
  }

  record Item(int key, int u) implements Comparable<Item> {
    @Override
    public int compareTo(Item o) {
      int cmp = Integer.compare(this.key, o.key);
      return cmp != 0 ? cmp : Integer.compare(this.u, o.u);
    }
  }

  record ChainTreeResult(List<List<Integer>> children, int[] depth) {}

  private static class FastScanner {
    private final InputStream in;
    private final byte[] buffer = new byte[1 << 16];
    private int ptr = 0;
    private int count = 0;

    public FastScanner(InputStream in) {
      this.in = in;
    }

    private int readByte() {
      if (ptr >= count) {
        ptr = 0;
        try {
          count = in.read(buffer);
        } catch (IOException e) {
          return -1;
        }
        if (count <= 0) return -1;
      }
      return buffer[ptr++];
    }

    public int nextInt() {
      int b = readByte();
      while (b <= ' ' && b != -1) b = readByte();
      if (b == -1) return -1;
      int sign = 1;
      if (b == '-') {
        sign = -1;
        b = readByte();
      }
      int res = 0;
      while (b >= '0' && b <= '9') {
        res = res * 10 + (b - '0');
        b = readByte();
      }
      return sign * res;
    }

    public long nextLong() {
      int b = readByte();
      while (b <= ' ' && b != -1) b = readByte();
      if (b == -1) return -1;
      long sign = 1;
      if (b == '-') {
        sign = -1;
        b = readByte();
      }
      long res = 0;
      while (b >= '0' && b <= '9') {
        res = res * 10 + (b - '0');
        b = readByte();
      }
      return sign * res;
    }
  }

}

