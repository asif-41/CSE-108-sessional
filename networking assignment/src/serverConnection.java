import javax.xml.crypto.Data;
import java.io.*;
import java.net.Socket;
import java.util.Scanner;

public class serverConnection extends Thread {

    private Socket connectionSocket;

    private String extension = new String("\n$CMD :\n");
    private User current = new User();
    private BufferedReader inFromClient;
    private DataOutputStream outToClient;


    serverConnection(Socket connectionSocket) {
        this.connectionSocket = connectionSocket;
    }
    public Socket getConnectionSocket() { return connectionSocket; }

    public void run(){
        try{

            BufferedReader inFromClient = new BufferedReader(new InputStreamReader(connectionSocket.getInputStream()));
            DataOutputStream outToClient = new DataOutputStream(connectionSocket.getOutputStream());

            outToClient.writeBytes(printInstructions() + extension);

            while(true) {

                String userReply = inFromClient.readLine();

                System.out.println("user response: " + userReply);

                if(userReply.equals("helpMe")) outToClient.writeBytes(printInstructions() + extension);
                else if(userReply.equals("login")) {

                    if(current.isLoggedIn() == true) {
                        outToClient.writeBytes("You are already logged in!\nlogout first!\n" + extension);
                        continue;
                    }

                    String username = new String(),password = new String(),admin = new String();

                    for(int i=0; i<3; i++) {

                        if(i==0) {
                            outToClient.writeBytes("Username:\n");
                            username = inFromClient.readLine();
                        }
                        else if(i==1) {
                            outToClient.writeBytes("Password:\n");
                            password = inFromClient.readLine();
                        }
                        else {
                            outToClient.writeBytes("Type:\n");
                            admin = inFromClient.readLine();
                        }
                    }
                    current = authentication(username, password,admin.equals("admin"));

                    if(current.getId() == -1) outToClient.writeBytes("Invalid username or password or type\n" + extension);
                    else if(current.isLoggedIn() == true) {
                        current = new User();
                        outToClient.writeBytes("You are logged in some other browser! Please close that first!\n" + extension);
                    }
                    else {
                        outToClient.writeBytes("Successfully logged in!\n" + extension);
                        changeToLoggedIn(current.getId() - 1,true);
                        current.setLoggedIn(true);
                    }
                }
                else if(userReply.equals("exit")) {
                    outToClient.writeBytes("exitting...\n");
                    if(current.getId() != -1) changeToLoggedIn(current.getId()-1, false);

                    break;
                }
                else if(userReply.substring(0, 4).equals("show")) {
                    if(current.getId() == -1) outToClient.writeBytes("You're not logged in\n" + extension);
                    else {
                        outToClient.writeBytes(showAllLoggedInUsers() + extension);
                        System.out.println("User feedback: " + userReply.substring(5, userReply.length()));
                    }
                }
                else if(userReply.substring(0, 6).equals("logout")) {
                    if(current.getId() == -1) outToClient.writeBytes("You're not logged in\n" + extension);
                    else {
                        outToClient.writeBytes("Successfully logged out!!\n" + extension);
                        changeToLoggedIn(current.getId() - 1, false);
                        System.out.println("User Feedback: " + userReply.substring(7, userReply.length()));
                        current = new User();
                    }


                }
                else if(userReply.substring(0, 6).equals("sendTo") && userReply.substring(6, 7).equals(" ")) {
                    if(current.getId() == -1) outToClient.writeBytes("You're not logged in" + extension);
                    else {
                        int k;
                        String userTo,msg;
                        k = getReciever(userReply);
                        userTo = userReply.substring(7, k);
                        msg = userReply.substring(k+1, userReply.length());

                        System.out.println(userTo + ": " + msg);
                        outToClient.writeBytes(extension);
                    }
                }
                else if(userReply.substring(0, 9).equals("sendToAll")) {

                    if(current.getId() == -1) outToClient.writeBytes("You're not logged in\n" + extension);
                    else if(current.isAdmin() == false) outToClient.writeBytes("You're not an admin! This privilege is only for admins!\n" + extension);
                    else {
                        String msg = new String("This is a message from admin:\n");
                        msg += userReply.substring(10, userReply.length());

                        sendMsgToAll(msg);
                        outToClient.writeBytes("msg sent to everyone\n" + extension);
                    }
                }

                System.out.println(current.print());
            }
            connectionSocket.close();

        }catch(Exception e) {
            System.err.println("error " + e);
        }
    }

    private static void sendMsgToAll(String msg) {

        int alive = 0;

        for(Socket x : server.haha) {

            if(x.isConnected()) {
                try{
                    DataOutputStream sending = new DataOutputStream(x.getOutputStream());
                    sending.writeBytes(msg + "\n");
                    alive++;
                }catch (Exception e) {
                    System.err.println("nothing! " + e);
                }

            }

        }

        System.out.println("in function: " + alive);

    }
    private int getReciever(String damn) {
        for(int i=7;;i++) {
            if(damn.charAt(i) == ' ') return i;
        }
    }
    private String printInstructions() throws Exception {

        String ret = new String();
        File file = new File("src/Instructions.txt");
        Scanner sc = new Scanner(file.getAbsoluteFile());

        while(sc.hasNextLine())
            ret += sc.nextLine() + "\n";

        return ret;
    }
    private User authentication(String username, String password, boolean admin) throws Exception {

        User ret = new User();

        File file = new File("src/Username.txt");
        Scanner sc = new Scanner(file.getAbsoluteFile());
        int save_count = Integer.parseInt(sc.nextLine());


        while(sc.hasNextLine()) {

            String info[] = new String[5];
            info = sc.nextLine().split(" ");
            User now = new User(Integer.parseInt(info[0]) , info[1] , info[2] , Boolean.parseBoolean(info[3]) , Boolean.parseBoolean(info[4]));

            if(now.getUsername().equals(username) && now.getPassword().equals(password) && now.isAdmin() == admin) {
                ret = now;
                break;
            }
        }

        return ret;
    }
    private void changeToLoggedIn(int id,boolean logginIn) throws Exception{

        File file = new File("src/Username.txt");
        Scanner sc = new Scanner(file.getAbsoluteFile());

        int save_count=0,i=0;
        save_count = Integer.parseInt(sc.nextLine());

        User input[] = new User[save_count];
        while(sc.hasNextLine()) {

            String info[] = new String[5];
            info = sc.nextLine().split(" ");
            input[i] = new User(Integer.parseInt(info[0]) , info[1] , info[2] , Boolean.parseBoolean(info[3]) , Boolean.parseBoolean(info[4]));
            i++;
        }
        input[id].setLoggedIn(logginIn);

        PrintWriter printWriter = new PrintWriter(file);
        printWriter.println(save_count);
        for(i=0;i<save_count;i++) printWriter.println(input[i].print());
        printWriter.close();
    }
    private String showAllLoggedInUsers() throws Exception {

        File file = new File("src/Username.txt");
        Scanner sc = new Scanner(file.getAbsoluteFile());

        int save_count,i=0;
        save_count = Integer.parseInt(sc.nextLine());

        String ret = new String("");

        for(i=0;i<save_count;i++) {
            String info[] = new String[5];
            info = sc.nextLine().split(" ");

            if(Boolean.parseBoolean(info[3]) == true) ret += "User " + info[1] + " is online\n";
        }
        return ret;
    }

}
