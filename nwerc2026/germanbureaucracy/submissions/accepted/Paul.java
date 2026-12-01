import java.util.*;

public class Paul {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        int h = sc.nextInt(), w = sc.nextInt();
        String[] grid = new String[h];
        for (int i = 0; i < h; i++) {
            grid[i] = sc.next();
        }
        int[][] pattern = {{0, 1, 2, 3}, {0, 1, 2, 3}, {2, 3, 0, 1}, {2, 3, 0, 1}};
        int[] count = new int[4];
        for (int i = 0; i < h; i++) {
            for (int j = 0; j < w; j++) {
                count[pattern[i%4][j%4]] += grid[i].charAt(j) == '.' ? 1 : 0;
            }
        }
        int k = 0;
        for (int l = 0; l < 4; l++) {
            if (count[l] > count[k]) k = l;
        }
        for (int i = 0; i < h; i++) {
            char[] s = grid[i].toCharArray();
            for (int j = 0; j < w; j++) {
                if (pattern[i%4][j%4] != k) s[j] = '#';
            }
            System.out.println(new String(s));
        }
    }
}
