import java.io.*;
import java.net.*;
import java.util.*;

public class server {

    static  List<Socket> haha = new ArrayList<>();

    public static void main(String argv[]) throws Exception {

        ServerSocket welcomeSocket = new ServerSocket( 1234);

        while(true) {
            Socket isFound = welcomeSocket.accept();
            Thread connection = new Thread(new serverConnection(isFound));

            haha.add(isFound);
            connection.start();

            int alive = 0;
            for(Socket x : haha) {
                if(!x.isClosed()) alive++;
            }
            System.out.println("Active " + alive);
        }
    }
}