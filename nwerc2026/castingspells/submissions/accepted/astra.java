import java.util.*;
import java.util.stream.*;
import java.io.*;

public class astra {
  public static void main(String[] args) throws IOException {
    BufferedReader br = new BufferedReader(new InputStreamReader(System.in));

    final var header = new StringTokenizer(br.readLine());
    final int n = Integer.parseInt(header.nextToken());
    final int s = Integer.parseInt(header.nextToken());

    // split high and low bits
    final int h = s / 2;
    final int l = s - h;

    // read spells into masks
    final var data = new StringTokenizer(br.readLine());
    final Map<String, Integer> spells = IntStream.range(0, s)
        .boxed()
        .collect(Collectors.toMap(
              i -> data.nextToken(),
              i -> s - i - 1));
    final int[] a = new int[n];
    final double[] f = new double[1<<18];
    for (int i = 0; i < n; i++) {
      final var row = new StringTokenizer(br.readLine());
      final int k = Integer.parseInt(row.nextToken());
      for (int j = 0; j < k; j++) {
        a[i] |= (1 << (spells.get(row.nextToken())));
      }
      f[a[i]]++;
    }

    // precalculate results for half
    double[] pre = new double[1<<18];
    for (int b = s; b --> 0;) {
      int w = (1 << b);
      for (int start = 0; start < (1 << s); start += 2 * w) {
        double sum = 0;
        for (int j = start + 2 * w; j --> start + w;) {
          sum += f[j];
        }
        for (int j = start + w; j --> start;) {
          double x = f[j];
          double y = f[j + w];
          f[j] = x + 0.5 * y;
          f[j + w] = 0.5 * x + y;
        }
        for (int j = start + w; j --> start;) {
          pre[j] += 0.5 * sum;
        }
      }
    }

    // join the other half and print
    double[] res = new double[n];
    double[] acc = new double[1 << 18];
    for (int i = 0; i < n; i++) {
      int hi = (a[i] >> l);
      int lo = (a[i] & ((1 << l) - 1));
      res[i] = 1 + pre[a[i]];
      for (int j = (1 << l); j --> 0;) {
        res[i] += acc[(hi << l) | j] / (1 << Integer.bitCount(j ^ lo));
      }
      for (int j = (1 << h); j --> 0;) {
        acc[(j << l) | lo] += 1.0 / (1 << Integer.bitCount(j ^ hi));
      }
    }
    System.out.println(Arrays.stream(res)
        .mapToObj(r -> String.format("%.10f", r))
        .collect(Collectors.joining(" ")));
  }
}
