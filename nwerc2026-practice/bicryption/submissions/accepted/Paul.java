import java.util.*;

public class Paul {
    static String caesar(String s, int k) {
        char[] t = s.toCharArray();
        for (int i = 0; i < t.length; i++) {
            t[i] = (char) (97 + ((int) t[i] - 97 + k + 26) % 26);
        }
        return new String(t);
    }

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        String who = sc.next();
        String s = sc.next();
        if (who.equals("Anna")) {
            System.out.println(caesar(s, -3) + " " + caesar(s, 3));
        } else if (who.equals("Ben")) {
            System.out.println(caesar(s, 5) + " " + caesar(s, -5));
        } else {
            String t = sc.next();
            for (int k = -10; k <= 10; k += 2) {
                if (caesar(s, k).equals(t)) {
                    System.out.println(Math.abs(k) == 6 ? "Anna" : "Ben");
                    System.out.println(caesar(s, k/2));
                }
            }
        }
    }
}
