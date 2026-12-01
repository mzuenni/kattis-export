import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.Arrays;
import java.util.StringTokenizer;

public class yasmine {
    private static boolean canEatAll(int[] dishes, int capacity) {
        Arrays.sort(dishes);
        int n = dishes.length;
        int[] change = new int[n + 1];

        for (int i = 0; i < n; i++) {
            int day = i + 1;
            int fridgeDays = Math.max(0, 2 * (day - dishes[i]));
            if (fridgeDays > day) {
                return false;
            }

            // Count the required fridge days as late as possible before eating.
            change[day - fridgeDays]++;
            change[day]--;
        }

        int needed = 0;
        long budget = 0;
        for (int day = 0; day < n; day++) {
            needed += change[day];
            budget += capacity - needed;
            // Every prefix must have enough fridge space for its total demand.
            if (budget < 0) {
                return false;
            }
        }
        return true;
    }

    public static void main(String[] args) throws IOException {
        BufferedReader reader = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer tokens = new StringTokenizer(reader.readLine());
        int n = Integer.parseInt(tokens.nextToken());
        int capacity = Integer.parseInt(tokens.nextToken());

        int[] dishes = new int[n];
        tokens = new StringTokenizer(reader.readLine());
        for (int i = 0; i < n; i++) {
            dishes[i] = Integer.parseInt(tokens.nextToken());
        }

        System.out.println(canEatAll(dishes, capacity) ? "possible" : "impossible");
    }
}
