#include<bits/stdc++.h>
using namespace std;

class Person{
    private:
    string name;
    string address;
    int age;

    public:
    Person(){}
    Person(string name,string address,int age):name(name),age(age),address(address){}

    virtual ~Person()=default;

    string getName(){
        return name;
    }
    int getAge(){
        return age;
    }
    string getAddress(){
        return address;
    }
};

class Player;
class User:public Person{
    private:
    string id;
    long long points=0;
    vector<Player*> players;

    public:

    User(string id,string name,string address,int age):Person(name,address,age),id(id){}

    vector<Player*> getPlayers(){
        return players;
    }

    void addPlayer(Player* newPlayer);

    long long getPoints(){
        return points;
    }

    string getId(){
        return id;
    }

    void updatePoint(int val){
        points+=val;
    }
};

class Player:public Person{
    private:
    string id;
    long long points;
    vector<User*>observer;

    public:
    Player(string id):Person("temp","temp",21),id(id){} 

    void addObserver(User* newUser){
        observer.push_back(newUser);
    }

    vector<User*> getObserver(){
        return observer;
    }

    void updatePoint(int newPoint){
        points+=newPoint;
        updateNewPoint(newPoint);
    }

    long long getPoint(){
        return points;
    }

    void updateNewPoint(int newPoint){
        for(auto it:observer){
            it->updatePoint(newPoint);
        }
    }
};

void User::addPlayer(Player* p) {
    players.push_back(p);
    points += p->getPoint();
    p->addObserver(this);
}

class Leaderboard{
    private: 
    map<string,Player*>players;
    map<string,User*>users;

    struct comp{
        bool operator()(User* user1,User* user2){
            if(user1->getPoints()!=user2->getPoints()){
                return user1->getPoints()>user2->getPoints();
            }else{
                return user1->getId()<user2->getId();
            }
        } 
    };

    set<User*,comp>rank;
    public:
    void addUser(string id,string name,string address,int age,vector<string>playerIds){
        User* user=new User(id,name,address,age);

        for(auto it:playerIds){
            if(players.count(it)==0){
                players[it]=new Player(it);
            }
            user->addPlayer(players[it]);
        } 
        rank.insert(user);
        users[id]=user;
    }

    void addScore(string playerId,int score){
        if(players.count(playerId)==0){
            players[playerId]=new Player(playerId);
        }

        Player* curPlayer=players[playerId];
        
        
        for(auto it:players[playerId]->getObserver()){
            rank.erase(it);
        }
        curPlayer->updateNewPoint(score);

        for(auto it:players[playerId]->getObserver()){
            rank.insert(it);
        }
    }

    vector<string> getTopK(int k){
        vector<string>ans;
        auto it=rank.begin();
        for(;it!=rank.end() && k>0 ; it++,k--){
            ans.push_back((*it)->getId());
        }
        return ans;
    } 
};

int main() {
    Leaderboard lb;

    lb.addUser("uB","aman","patna",21,{"p1", "p2"});
    lb.addUser("uA","amit","simla",23,{"p2"});

    for (auto &s : lb.getTopK(2)) cout << s << " "; // uA uB
    cout << endl;

    lb.addScore("p2", 10);
    for (auto &s : lb.getTopK(2)) cout << s << " "; // uA uB
    cout << endl;

    lb.addScore("p1", 3);
    for (auto &s : lb.getTopK(1)) cout << s << " "; // uA
    cout << endl;

    lb.addScore("p2", -5);
    for (auto &s : lb.getTopK(5)) cout << s << " "; // uA uB
}
