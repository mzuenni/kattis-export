import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.Arrays;

public class rglinf {
  public static void main(String[] args) throws IOException {
    BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
    int n = Integer.parseInt(br.readLine());

    Line[] l = new Line[n];
    for (int i = 0; i < n; i++) {
      String[] s = br.readLine().split(" ");
      l[i] = new Line(Long.parseLong(s[0]), Long.parseLong(s[1]));
    }
    Arrays.sort(l);

    double res = 0;

    for (int i = 0, j = 0; i < n; i++) {
      while (j >= 2
          && (l[i].t(l[j-1]) < l[j-1].t(l[j-2])
              || Math.abs(l[j-1].v - l[j].v) < 1e-9)) {
        j -= 1;
      }
      if (j > 0) {
        res = Math.max(res, l[i].t(l[j-1]));
      }
      l[j] = l[i];
      j += 1;
    }

    System.out.println(res);
  }

  record Line(double s, double v) implements Comparable<Line> {
    @Override
    public int compareTo(Line other) {
      int res = 0;
      if (res == 0) res = Double.compare(v, other.v);
      if (res == 0) res = Double.compare(s, other.s);
      return res;
    }

    double t(Line a) {
      return (s-a.s)/(a.v-v);
    }
  }
}
