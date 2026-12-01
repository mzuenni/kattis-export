import java.math.*;
import java.util.*;
import java.util.stream.*;

public class Paul {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int n = sc.nextInt();
        String digits = "";
        for (int i = 0; i < n; i++) digits += sc.next();
        Random rng = new Random(123);
        for (int t = 0; t < 500; t++) {
            List<Character> list = digits.chars()
                .mapToObj(c -> (char) c).
                collect(Collectors.toList());
            Collections.shuffle(list, rng);
            if (list.get(0) == '0') continue;
            for (int k = 0; k < 5; k++) {
                String str = list.stream().map(String::valueOf)
                    .collect(Collectors.joining());
                BigInteger num = new BigInteger(str);
                if (num.isProbablePrime(50)) {
                    System.out.println(str);
                    return;
                }
                list.add(digits.charAt(rng.nextInt(digits.length())));
            }
        }
        System.out.println("impossible");
    }
}
