import java.math.*;
import java.util.*;

public class PaulBigIntegerRecursive {
    class Node {
        int size;
        List<Node> children;
        BigInteger[] dp;

        public Node() {
            this.size = 1;
            this.children = new ArrayList<Node>();
        }

        void compute(int k) {
            for (Node n: children) {
                n.compute(k);
                size += n.size;
            }
            dp = new BigInteger[k+1];
            for (int a = 0; a <= k; a++) {
                dp[a] = BigInteger.valueOf(size);
                for (int b = 0; b <= a; b++) {
                    for (Node n: children) {
                        BigInteger cur = BigInteger.valueOf(size - n.size)
                            .add(BigInteger.valueOf(b+1).multiply(n.dp[a-b]));
                        dp[a] = dp[a].max(cur);
                    }
                }
            }
        }
    }

    void run() {
        Scanner sc = new Scanner(System.in);

        int n = sc.nextInt();
        int k = sc.nextInt();

        Node[] nodes = new Node[n];
        for (int i = 0; i < n; i++) {
            nodes[i] = new Node();
        }

        for (int i = 1; i < n; i++) {
            int p = sc.nextInt() - 1;
            nodes[p].children.add(nodes[i]);
        }

        nodes[0].compute(k);
        System.out.println(nodes[0].dp[k]);
    }

    public static void main(String[] args) {
        new PaulBigIntegerRecursive().run();
    }
}
