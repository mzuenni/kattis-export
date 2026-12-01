import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.stream.IntStream;

public class rglInline {

  public static void main(String[] args) throws IOException {
    String s = new BufferedReader(new InputStreamReader(System.in)).readLine();

    int res = 0;
    boolean[] stuck = new boolean[s.length()];
    for (int i = s.length(); i --> 0;) {
      stuck[i - "NWERC".indexOf(s.charAt(i))] = true;
      if (stuck[i]) {
        res++;
      }
    }

    System.out.printf("%d\n", res);
  }
}

