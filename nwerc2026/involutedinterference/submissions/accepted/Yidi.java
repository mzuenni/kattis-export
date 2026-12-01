import java.util.Scanner;

public class Yidi {
	public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        int N = 252;
        String T = sc.next();
        String s = sc.next();
        String ans = "";
        if (T.equals("Alice")) {
            s += '1';
            while (s.length() < N-1) s += '0';
            s += '1';
            ans = s;
            for (int i=0; i<N; i++) ans += '0';
        } else if (T.equals("Bob")) {
            s += '1';
            while (s.length() < N-1) s += '0';
            s += '1';
            ans = s;
            for (int i=0; i<2*N; i++) ans += '0';
        } else {
            String a = "";
            String b = "";
            for (int i=0; i<2*N; i++) a += (char)Math.min(s.charAt(i), s.charAt(i+2*N));
            for (int i=0; i<3*N; i++) b += (char)Math.min(s.charAt(i), s.charAt(i+3*N));

            a += a + a;
            b += b + b;
            for (int i=0; i<2*N; i++) {
                boolean ok = a.charAt(i) == '1';
                for (int j=1; j<=N; j++) if (a.charAt(i+j) != '0') ok = false;
                if (ok) {
                    a = a.substring(i + N + 1, i + 2*N);
                    int last = 0;
                    for (int j=0; j<a.length(); j++) if (a.charAt(j) == '1') last = j;
                    a = a.substring(0, last);
                    break;
                }
            }
            for (int i=0; i<3*N; i++) {
                boolean ok = b.charAt(i) == '1';
                for (int j=1; j<=2*N; j++) if (b.charAt(i+j) != '0') ok = false;
                if (ok) {
                    b = b.substring(i + 2*N + 1, i + 3*N);
                    int last = 0;
                    for (int j=0; j<b.length(); j++) if (b.charAt(j) == '1') last = j;
                    b = b.substring(0, last);
                    break;
                }
            }
            ans = a + '\n' + b;
        }
        System.out.println(ans);
	}
}
