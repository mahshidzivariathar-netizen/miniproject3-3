#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Position {
public:
    int x, y;
    Position(int a=0,int b=0) { x=a; y=b; }
    bool operator==(const Position &p) const { return x==p.x && y==p.y; }
    bool operator<(const Position &p) const { return x<p.x || (x==p.x && y<p.y); }
    int distance(const Position &p) const {
        int dx=x-p.x; if(dx<0) dx=-dx;
        int dy=y-p.y; if(dy<0) dy=-dy;
        return dx+dy;
    }
};

class Unit {
public:
    int id;
    string name;
    int hp;
    int attackPower;
    int defensePower;
    Position pos;
    Unit(int i=0,string n="",int h=100,int a=10,int d=5) {
        id=i; name=n; hp=h; attackPower=a; defensePower=d;
    }
    virtual void move(Position p) { pos=p; cout << name << " moved (" << pos.x << "," << pos.y << ")\n"; }
    virtual void attack(Unit &target) {
        int dmg=attackPower-target.defensePower;
        if(dmg<0) dmg=0;
        target.hp-=dmg; if(target.hp<0) target.hp=0;
        cout << name << " attacks " << target.name << " dmg=" << dmg << "\n";
    }
    bool isAlive() const { return hp>0; }
    void printStatus() { cout << id << " " << name << " HP=" << hp << " pos=(" << pos.x << "," << pos.y << ")\n"; }
    int getPower() const { return attackPower; }
    bool operator==(const Unit &u) const { return hp==u.hp; }
    int operator+(const Unit &u) const { return attackPower + u.attackPower; }
};

class Knight : public Unit {
public:
    Knight(int i,string n) : Unit(i,n,150,20,15) {}
};
class Mage : public Unit {
public:
    Mage(int i,string n) : Unit(i,n,70,25,5) {}
};
class Archer : public Unit {
public:
    Archer(int i,string n) : Unit(i,n,80,18,8) {}
};

class GameMap {
public:
    int width, height;
    vector<vector<Unit*>> grid;
    GameMap(int w=6,int h=6) : width(w), height(h) { grid.resize(h, vector<Unit*>(w,nullptr)); }
    bool placeUnit(Unit *u, Position p) {
        if(p.x<0||p.x>=width||p.y<0||p.y>=height) return false;
        if(grid[p.y][p.x]!=nullptr) return false;
        grid[p.y][p.x]=u; u->pos=p; return true;
    }
    void moveUnit(Unit *u, Position p) {
        if(!u) return;
        grid[u->pos.y][u->pos.x]=nullptr;
        if(placeUnit(u,p)) cout << u->name << " placed (" << p.x << "," << p.y << ")\n";
    }
    void printMap() {
        for(int i=0;i<height;i++){
            for(int j=0;j<width;j++){
                if(grid[i][j]) cout << grid[i][j]->name[0] << " ";
                else cout << ". ";
            }
            cout << "\n";
        }
    }
};

class TurnManager {
public:
    vector<Unit*> turnOrder;
    static int currentTurn;
    void addUnit(Unit *u) { turnOrder.push_back(u); }
    void nextTurn() {
        if(turnOrder.empty()) return;
        do {
            currentTurn=(currentTurn+1)%turnOrder.size();
        } while(!turnOrder[currentTurn]->isAlive());
        cout << "Turn: " << turnOrder[currentTurn]->name << "\n";
    }
    Unit* currentUnit() { 
        if(turnOrder.empty()) return nullptr;
        return turnOrder[currentTurn]; 
    }
    void removeDead() {
        for(int i=0;i<turnOrder.size();){
            if(!turnOrder[i]->isAlive()) turnOrder.erase(turnOrder.begin()+i);
            else i++;
        }
    }
};
int TurnManager::currentTurn=-1;

class CombatEngine {
public:
    static void combat(Unit &a, Unit &b) { a.attack(b); }
};

int main() {
    int n;
    cout << "Number of units: ";
    cin >> n;
    vector<Unit*> units;
    GameMap map(6,6);
    TurnManager tm;
    for(int i=0;i<n;i++){
        string type,name;
        int x,y;
        cout << "Enter type(Knight/Mage/Archer), name, x, y: ";
        cin >> type >> name >> x >> y;
        Unit *u=nullptr;
        if(type=="Knight") u=new Knight(100+i,name);
        else if(type=="Mage") u=new Mage(100+i,name);
        else if(type=="Archer") u=new Archer(100+i,name);
        if(u){
            units.push_back(u);
            map.placeUnit(u, Position(x,y));
            tm.addUnit(u);
        }
    }
    map.printMap();
    tm.nextTurn();
    tm.currentUnit()->move(Position(1,1));
    tm.nextTurn();
    if(units.size()>1) CombatEngine::combat(*units[1], *units[0]);
    tm.removeDead();
    tm.nextTurn();
    if(units.size()>2) CombatEngine::combat(*units[2], *units[1]);
    tm.removeDead();
    cout << "\n--- Unit Status ---\n";
    for(auto u: units) u->printStatus();
    cout << "\n--- Map ---\n";
    map.printMap();
    for(auto u: units) delete u;
    return 0;
}
