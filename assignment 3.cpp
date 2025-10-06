#include <iostream>
using namespace std;

class Unit
{
    int range,hp,cost,damage,stepSize,position,rc;
    bool alive;

public:
    Unit(int range,int hp,int cost,int damage,int stepSize,int rc,int position)
    {
        this->range=range;
        this->hp=hp;
        this->cost=cost;
        this->damage=damage;
        this->stepSize=stepSize;
        this->position=position;
        this->rc=rc;
        alive=true;
    }
    int getHP() { return hp; }
    int getCost() { return cost; }
    int getRange() { return range; }
    bool ifExist() { return alive; }
    int getDamage() { return damage; }
    int getPosition() { return position; }
    int getReturnCoin() { return rc; }
    void gotHit(int p)
    {
        hp -= p;
        if( !(hp>0) ) alive=false;
    }
    void moveForward()
    {
        if(position > stepSize) position -= stepSize;
    }
};

class Archer:public Unit
{
public:
    Archer(int p) : Unit(50,100,150,25,25,0,100) {}
};

class AdvancedArcher:public Unit
{
public:
    AdvancedArcher(int p) : Unit(50,120,600,50,30,0,100) {}
};

class EnemyTower:public Unit
{
public:
    EnemyTower() : Unit(200,300,0,40,0,0,0) {}
};

class Bowman:public Unit
{
public:
    Bowman(int p) : Unit(110,60,100,10,0,40,100) {}
};

class AdvancedBowman:public Unit
{
public:
    AdvancedBowman(int p) : Unit(130,85,200,15,0,60,100) {}
};

int main()
{
    Unit *w,*tower;
    int c=1600,r=1,choice;

    tower=new EnemyTower;

    while(1)
    {
        cout << "Coin Remaining: " << c << endl;

        if(c == 0) {
            cout << "You don't have any coin!" << endl << "You've lost the game!!" << endl;
            delete tower;
            break;
        }

        cout << "choose your option:" << endl;
        cout << "1. Archer(cost 150)" <<endl;
        cout << "2. Advanced Archer(cost 600)" <<endl;
        cout << "3. Bowman(cost 100)" <<endl;
        cout << "4. Advanced Bowman(cost 200)" <<endl;

        cin >> choice;

        switch(choice)
        {
            case 1: w =  new Archer(0);
                    break;
            case 2: w = new AdvancedArcher(0);
                    break;
            case 3: w =  new Bowman(0);
                    break;
            default : w = new AdvancedBowman(0);
                    break;
        }
        c -= w->getCost();

        if(c < 0) {
            cout << "You don't have enough coin to buy this soldier" << endl << "You've lost the game" << endl;
            delete w;
            delete tower;
            break;
        }

        while(1)
        {
            cout << endl;
            cout << "Round " << r << endl;
            cout << "Soldier key " << choice << endl;
            cout << "Position " << w->getPosition() << " Health " << w->getHP() << " Range " << w->getRange() << endl;
            cout << "Tower" << endl;
            cout << "Health " << tower->getHP() << endl;

            if(r % 2 == 1)
            {
                cout << "soldier is activated!" << endl;
                if(w->getPosition() - w->getRange() <= 0) tower->gotHit(w->getDamage());
                else w->moveForward();
            }
            else
            {
                cout << "enemey is attacking!" << endl;
                w->gotHit(tower->getDamage());
            }
            cout << endl;

            r++;
            if( !w->ifExist() || !tower->ifExist() ) break;
        }
        c += w->getReturnCoin();

        delete w;

        if( !tower->ifExist() )
        {
            cout << "Player won!!" << endl;
            delete tower;
            break;
        }
    }
    return 0;
}
