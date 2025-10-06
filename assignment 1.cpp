#include <iostream>
#include <cmath>
#include <sstream>
#include <cstdio>
#include <cstdlib>

using namespace std;

#define GRIDSIZE 4
#define UP      0
#define DOWN    2
#define LEFT    3
#define RIGHT   1
#define MAX_SHOTS 3

string to_string(int x) {
    std::string out_string;
    std::stringstream ss;
    ss << x;
    return ss.str();
}


class Position {

    int x, y;

public:

    Position (int x, int y) {
        this->x = x;
        this->y = y;
    }

    Position() {

        x=0;
        y=0;

        while(!x && !y)
        {
            x = rand() % 4;
            y = rand() % 4;
        }
    }

    void moveRight() {

        if(x==GRIDSIZE-1) return;
        else x++;

    }

    void moveLeft() {

        if(x==0) return;
        else x--;

    }

    void moveUp() {

        if(y==GRIDSIZE-1) return;
        else y++;

    }

    void moveDown() {

        if(y==0) return;
        else y--;

    }

    bool isAdjacent(Position p) {

        int x1,y1,P;

        x1=p.getX();
        y1=p.getY();

        P=abs(x1-x)+abs(y1-y);

        if(P==1) return true;
        else return false;
    }

    bool isSamePoint(Position p) {

        int x1,y1,P;

        x1=p.getX();
        y1=p.getY();

        P=abs(x1-x)+abs(y1-y);

        if(P==0) return true;
        else return false;
    }

    int getX() {
        return x;
    }

    int getY() {
        return y;
    }

};


class Wumpus {

    bool killed;
    Position p;

public:

    Wumpus(int x, int y) {
        p = Position(x, y);
        killed = false;
    }

    Wumpus() {

        p=Position();
        killed=false;
    }

    void kill() {
        killed = true;
    }

    Position getPosition() {
        return p;
    }

    bool ifKilled() {
        return killed;
    }

};


class Player {

    int direction;
    int total_shots;
    bool killed;
    Position p;

public:

    Player() {

        direction=UP;
        p=Position(0,0);
        total_shots=MAX_SHOTS;
        killed=false;

    }

    void turnLeft() {

        if(direction==UP) direction=LEFT;
        else if(direction==RIGHT) direction=UP;
        else if(direction==LEFT) direction=DOWN;
        else if(direction==DOWN) direction=RIGHT;

    }

    void turnRight() {

        if(direction==UP) direction=RIGHT;
        else if(direction==RIGHT) direction=DOWN;
        else if(direction==LEFT) direction=UP;
        else if(direction==DOWN) direction=LEFT;

    }

    void moveForward() {

        if(direction==UP) p.moveUp();
        else if(direction==RIGHT) p.moveRight();
        else if(direction==LEFT) p.moveLeft();
        else if(direction==DOWN) p.moveDown();

    }

    bool isAdjacent(Position pos) {
        return p.isAdjacent(pos);
    }

    bool isSamePoint(Position pos) {
        return p.isSamePoint(pos);
    }

    int getDirection() {
        return direction;
    }

    Position getPosition() {
        return p;
    }

    void kill() {
        killed = true;
    }

    int getBulletCount() {
        return total_shots;
    }

    void bulletShot() {
        total_shots--;
    }

    string getPositionInfo() {
        return "Player is now at " + to_string(p.getX()) + ", " + to_string(p.getY());
    }

    string getDirectionInfo() {
        string s;
        if (direction == UP) s = "up";
        if (direction == DOWN) s = "down";
        if (direction == LEFT) s = "left";
        if (direction == RIGHT) s = "right";
        return "Player is moving at direction: " + s;
    }

};


class Pit{

    Position p;

public:

    Pit() {}

    Pit(int x,int y){
        p=Position(x,y);

    }

    Position getPosition() {
        return p;
    }

};


class WumpusWorld {

private:

    Pit pit;
    Player player;
    Wumpus wumpus;
    Position gold_position;
    bool ended;

public:

    WumpusWorld() {

        ended=false;
        Position haha;

        while(1)
        {
            haha=Position();
            if(wumpus.getPosition().isSamePoint(haha) == false) break;
        }
        gold_position=Position(haha.getX(),haha.getY());

        while(1)
        {
            haha=Position();
            if(wumpus.getPosition().isSamePoint(haha) == false && gold_position.isSamePoint(haha) == false) break;
        }
        pit=Pit(haha.getX(),haha.getY());
    }

    WumpusWorld(int wumpus_x, int wumpus_y) {

        wumpus=Wumpus(wumpus_x,wumpus_y);
        ended=false;

        Position haha;

        while(1)
        {
            haha=Position();
            if(wumpus.getPosition().isSamePoint(haha) == false) break;
        }
        gold_position=Position(haha.getX(),haha.getY());

        while(1)
        {
            haha=Position();
            if(wumpus.getPosition().isSamePoint(haha) == false && gold_position.isSamePoint(haha) == false) break;
        }
        pit=Pit(haha.getX(),haha.getY());
    }

    WumpusWorld(int wumpus_x, int wumpus_y, int gold_x, int gold_y) {

        wumpus=Wumpus(wumpus_x,wumpus_y);
        gold_position=Position(gold_x,gold_y);
        ended=false;

        Position haha;

        while(1)
        {
            haha=Position();
            if(wumpus.getPosition().isSamePoint(haha) == false && gold_position.isSamePoint(haha) == false) break;
        }
        pit=Pit(haha.getX(),haha.getY());
    }

    WumpusWorld(int wumpus_x, int wumpus_y, int gold_x, int gold_y, int pit_x, int pit_y) {

        pit=Pit(pit_x,pit_y);
        wumpus=Wumpus(wumpus_x,wumpus_y);
        gold_position=Position(gold_x,gold_y);
        ended=false;

    }

    void moveForward() {
        player.moveForward();
        return showGameState();
    }

    void turnLeft() {
        player.turnLeft();
        return showGameState();
    }

    void turnRight() {
        player.turnRight();
        return showGameState();
    }

    void shoot() {

        int d,k;
        Position w,p;

        k=0;
        d=player.getDirection();
        w=wumpus.getPosition();
        p=player.getPosition();

        if( wumpus.ifKilled() ) cout << "There is no wumpus" << endl;
        else if( !player.getBulletCount() ) cout << "You have no bullet left! :(" << endl;
        else
        {
            if(d==UP && (w.getX()==p.getX() && w.getY()>p.getY()) ) k=1;
            else if(d==DOWN && (w.getX()==p.getX() && w.getY()<p.getY()) ) k=1;
            else if(d==RIGHT && (w.getY()==p.getY() && w.getX()>p.getX()) ) k=1;
            else if(d==LEFT && (w.getY()==p.getY() && w.getX()<p.getX()) ) k=1;

            if(k==1)
            {
                cout << "Wumpus is killed :D" << endl;
                wumpus.kill();
            }
            else cout << "Wumpus is still in it's position :(" << endl;

            player.bulletShot();
        }

        return showGameState();
    }

    void showGameState() {
        cout << player.getPositionInfo() << endl;
        cout << player.getDirectionInfo() << endl;

        if (player.isAdjacent(wumpus.getPosition()) && !wumpus.ifKilled() ) {
            cout << "stench!" << endl;
        }

        if (player.isSamePoint(wumpus.getPosition()) && !wumpus.ifKilled() ) {
            cout << "Player is killed!" << endl;
            player.kill();
            cout << "Game over!" << endl;
            ended = true;
        }

        if (player.isAdjacent(pit.getPosition()) ) {
            cout << "breeze!" << endl;
        }

        if (player.isSamePoint(pit.getPosition()) ) {
            cout << "Player is killed!" << endl;
            player.kill();
            cout << "Game over!" << endl;
            ended = true;
        }

        if (player.isSamePoint(gold_position)) {
            cout << "Got the gold!" << endl;
            cout << "Game ended, you won!" << endl;
            ended = true;
        }
    }

    bool isOver() {
        return ended;
    }

};


int main()
{
    FILE *fp;
    fp=fopen("input.txt","r");

    int c, wumpus_x, wumpus_y, gold_x, gold_y, pit_x, pit_y;

    fscanf(fp,"%d %d %d %d %d %d",&wumpus_x,&wumpus_y,&gold_x,&gold_y,&pit_x,&pit_y);
    fclose(fp);

    WumpusWorld w(wumpus_x, wumpus_y, gold_x, gold_y, pit_x, pit_y);
    w.showGameState();
    while (!w.isOver()) {
        cout << "1: move forward" << endl;
        cout << "2: Turn left" << endl;
        cout << "3: Turn right" << endl;
        cout << "4: Shoot" << endl;
        cin >> c;
        if (c == 1) {
            w.moveForward();
        } else if (c == 2) {
            w.turnLeft();
        } else if (c == 3) {
            w.turnRight();
        } else if (c == 4) {
            w.shoot();
        }
    }
    return 0;
}
