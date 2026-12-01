import java.util.*;

public class PaulOveruse {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int c = sc.nextInt();
        int d = sc.nextInt();
        int x = sc.nextInt();
        int p = sc.nextInt();
        x = (x+p-1) / p;
        if (c == 0) {
            System.out.println("0 " + (d/2) + "\n0 " + (d-d/2));
        } else {
            int c1 = (c == 2 && x%2 == 0 && 2*x == c+2*d) ? 2 : 1;
            int d1 = (x-c1+1) / 2;
            System.out.println(c1 + " " + d1);
            System.out.println((c-c1) + " " + (d-d1));
        }
    }
}
