import java.io.*;
import java.net.*;
import java.util.Scanner;

public class client2 {

    public static void main(String argv[]) throws Exception {

        Socket clientSocket = new Socket("localhost" , 1234);

        String cmd = new String(""),outputFromServer = new String("");
        Scanner sc = new Scanner(System.in);

        DataOutputStream outToServer = new DataOutputStream(clientSocket.getOutputStream());
        BufferedReader inFromServer = new BufferedReader(new InputStreamReader(clientSocket.getInputStream()));

        while(true) {

            while(true) {
                outputFromServer = inFromServer.readLine();
                System.out.println(outputFromServer);

                if(outputFromServer.equals("$CMD :")) break;
                if(outputFromServer.equals("Username:")) break;
                if(outputFromServer.equals("Password:")) break;
                if(outputFromServer.equals("Type:")) break;
                if(outputFromServer.equals("exitting...")) break;
            }
            if(outputFromServer.equals("exitting...")) break;

            cmd = sc.nextLine();
            outToServer.writeBytes(cmd+"\n");
        }
        clientSocket.close();
    }
}