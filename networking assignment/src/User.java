public class User {

    int id;
    boolean isLoggedIn,isAdmin;
    String username,password;

    public User() {
        id = -1;
        username = "";
        password = "";
        isAdmin = false;
        isLoggedIn = false;
    }

    public User(int id,String username,String password,boolean isLoggedIn,boolean isAdmin) {
        this.id = id;
        this.username = username;
        this.password = password;
        this.isAdmin = isAdmin;
        this.isLoggedIn = isLoggedIn;
    }

    public String print() {
        String printtThis = String.valueOf(id) + " " + username + " " + password + " " +  String.valueOf(isLoggedIn) + " " + String.valueOf(isAdmin);
        return printtThis;
    }

    public int getId() {
        return id;
    }

    public void setId(int id) {
        this.id = id;
    }

    public boolean isLoggedIn() {
        return isLoggedIn;
    }

    public void setLoggedIn(boolean loggedIn) {
        isLoggedIn = loggedIn;
    }

    public boolean isAdmin() {
        return isAdmin;
    }

    public void setAdmin(boolean admin) {
        isAdmin = admin;
    }

    public String getUsername() {
        return username;
    }

    public void setUsername(String username) {
        this.username = username;
    }

    public String getPassword() {
        return password;
    }

    public void setPassword(String password) {
        this.password = password;
    }
}
