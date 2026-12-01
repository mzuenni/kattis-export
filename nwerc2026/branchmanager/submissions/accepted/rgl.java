import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.Arrays;
import java.util.stream.IntStream;

public class rgl {
  private static final long mask = (1L << 32L) -1;

  public static void main(String[] args) throws IOException {
    BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
    String[] nm = br.readLine().split(" ");
    String[] ps = br.readLine().split(" ");

    int n = Integer.parseInt(nm[0]);
    int m = Integer.parseInt(nm[1]);
    long[] cc = new long[n-1];
    for (int i = 0; i < n-1; i++) {
      cc[i] = ((Long.parseLong(ps[i])-1) << 32) | (i+1);
    }
    Arrays.sort(cc);

    double[][] best = new double[n][m+1];
    for (int i = n, j = n-1, k = j; i --> 0; k = j) {
      while (k > 0 && cc[k-1] >= ((long) (i+1) << 32L)) --k; j = k;
      while (j > 0 && cc[j-1] >= ((long) (i  ) << 32L)) --j;

      double basic = 1;
      for (int z = k; z --> j;) {
        basic += best[(int) (cc[z] & mask)][0];
      }
      best[i][0] = basic;

      for (int z = k; z--> j;) {
        int c = (int) (cc[z] & mask);
        for (int a = 0; a <= m; a++) {
          for (int b = 0; a+b <= m; b++) {
            best[i][a+b] = Math.max(best[i][a+b], best[c][a]*(b+1) + (basic-best[c][0]));
          }
        }
      }
    }
    System.out.printf("%.20f\n", best[0][m]);
  }
}
