import java.util.*;

public class Paul {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int c = sc.nextInt();
        int d = sc.nextInt();
        int x = sc.nextInt();
        int p = sc.nextInt();
        x = (x+p-1) / p;
        int c1, d1;
        if (c == 0) {
            c1 = 0;
            d1 = d/2;
        } else if (2*x == c+2*d) {
            if (x%2 == 1) {
                d1 = Math.min(d, x/2);
                c1 = x-2*d1;
            } else if (c == 2) {
                c1 = 0;
                d1 = x/2;
            } else {
                d1 = Math.min(d, (x-2)/2);
                c1 = x-2*d1;
            }
        } else {
            d1 = Math.min(d, x/2);
            c1 = Math.max(1, x-2*d1);
        }
        System.out.println(c1 + " " + d1);
        System.out.println((c-c1) + " " + (d-d1));
    }
}
