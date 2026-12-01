import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.stream.IntStream;

/**
 * Enterprise-grade solution.
 */
public class rgl {

  public static void main(String[] args) throws IOException {
    BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
    String s = br.readLine();

    System.out.printf(
        "%d\n",
        IntStream.rangeClosed(0, s.length() - 1)
            .filter(i -> s.charAt(i) >= 'A' && s.charAt(i) <= 'Z')
            .map(
                i -> i - switch (s.charAt(i)) {
                  case 'N' -> 0;
                  case 'W' -> 1;
                  case 'E' -> 2;
                  case 'R' -> 3;
                  case 'C' -> 4;
                  default -> 0;
                })
            .distinct()
            .count());
  }
}

