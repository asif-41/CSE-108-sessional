import java.io.BufferedReader;
import java.io.DataOutputStream;
import java.io.InputStreamReader;
import java.net.Socket;
import java.util.Scanner;

public class iAmAClient extends Thread {

    private Socket clientSocket;
    private String cmd,outputFromServer;
    private DataOutputStream outToServer;
    private BufferedReader inFromServer;

    public iAmAClient(Socket client) throws Exception{
        try{
            outToServer = new DataOutputStream(client.getOutputStream());
            inFromServer = new BufferedReader(new InputStreamReader(client.getInputStream()));
            clientSocket = client;
        }catch (Exception e) {
            System.err.println("error in catching the socket!");
        }
    }
    public void run() {

        Scanner sc = new Scanner(System.in);

        try{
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
                outToServer.writeBytes(cmd);
            }
            clientSocket.close();

        }catch (Exception e) {
            System.err.println(e);
        }
    }
}
