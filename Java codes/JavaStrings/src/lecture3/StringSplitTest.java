package lecture3;

import java.util.StringTokenizer;

public class StringSplitTest {
    public static void main(String[] args) {
        String test = "abc,def,123";
        String[] out = test.split(",");
        System.out.println(out[0]);
        System.out.println(out[1]);
        System.out.println(out[2]);

        /*
        String t = new String("abc,def,123");
        StringTokenizer tokens = new StringTokenizer(t, ",");
        System.out.println(tokens.countTokens());
        while (tokens.hasMoreTokens()) {
            System.out.println(tokens.nextToken());
        }
        */
    }
}
