import java.util.*;

public class Paul {
    int[] parent, size;

    int find(int x) {
        int y = x;
        while (parent[y] != y) y = parent[y];
        while (x != y) {
            int z = parent[x];
            parent[x] = y;
            x = z;
        }
        return x;
    }

    boolean unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return true;
        if (size[x] < size[y]) {
            parent[x] = y;
            size[y] += size[x];
        } else {
            parent[y] = x;
            size[x] += size[y];
        }
        return true;
    }

    void solve() {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        int m = sc.nextInt();
        int k = sc.nextInt();

        parent = new int[n];
        size = new int[n];
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            size[i] = 1;
        }

        while (m --> 0) {
            int t = sc.nextInt();
            int[] v = new int[t];
            for (int i = 0; i < t; i++) {
                v[i] = sc.nextInt() - 1;
            }
            for (int i = 0; i < 2*t-2; i++) {
                int a = i, b = (i+k) % (2*t-2);
                if (a >= t) a = 2*t-2-a;
                if (b >= t) b = 2*t-2-b;
                unite(v[a], v[b]);
            }
        }

        if (find(0) == find(n-1)) {
            System.out.println("possible");
        } else {
            System.out.println("impossible");
        }
    }

    public static void main(String[] args) {
        new Paul().solve();
    }
}

