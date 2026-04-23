#include "specker1n.cpp"
using namespace std;

class Player{
public:
    Player(const string &n): name(n) {}
    virtual ~Player() {}
    virtual const string& getType() const=0;
    virtual Move play(const State &s)=0;
    friend ostream &operator << (ostream &out, const Player &player){
        out<<player.getType()<<" player "<<player.name;
        return out;
    };

protected:
    string name;
};

class GreedyPlayer: public Player{
public:
    GreedyPlayer(const string &n): Player(n), type("Greedy") {}
    virtual const string& getType() const override {return type;}
    virtual Move play(const State &s) override{
        int maxc=s.getCoins(0);
        int maxh=0;
        for (int i=0; i<s.getHeaps(); i++){
            if(s.getCoins(i)>maxc){
                maxc=s.getCoins(i);
                maxh=i;
            }
            else continue;
        }
        Move Greedy(maxh,s.getCoins(maxh),0,0);
        return Greedy;
    }

private:
    string type;
};

class SpartanPlayer: public Player{
public:
    SpartanPlayer(const string &n): Player(n), type("Spartan") {}
    virtual const string& getType() const override {return type;}
    virtual Move play(const State &s) override{
        int maxc=s.getCoins(0);
        int maxh=0;
        for (int i=0; i<s.getHeaps(); i++){
            if(s.getCoins(i)>maxc){
                maxc=s.getCoins(i);
                maxh=i;
            }
            else continue;
        }
        Move Spartan(maxh,1,0,0);
        return Spartan;
    }

private:
    string type;
};

class SneakyPlayer: public Player{
public:
    SneakyPlayer(const string &n): Player(n), type("Sneaky") {}
    virtual const string& getType() const override {return type;}
    virtual Move play(const State &s) override{
        int minc=s.getCoins(0);
        int minh=0;
        for (int i=0; i<s.getHeaps(); i++){
            if(minc==0 && s.getCoins(i)!=0) {
                minc=s.getCoins(i);
                minh=i;
            }
            if(s.getCoins(i)<minc && s.getCoins(i)!=0){
                minc=s.getCoins(i);
                minh=i;
            }
            else continue;
        }
        Move Sneaky(minh,minc,0,0);
        return Sneaky;
    }

private:
    string type;
};

class RighteousPlayer: public Player{
public:
    RighteousPlayer(const string &n): Player(n), type("Righteous") {}
    virtual const string& getType() const override {return type;}
    virtual Move play(const State &s) override{
        int maxc=s.getCoins(0);
        int maxh=0;
        int minc=s.getCoins(0);
        int minh=0;
        for (int i=0; i<s.getHeaps(); i++){
            if(s.getCoins(i)>maxc){
                maxc=s.getCoins(i);
                maxh=i;
            }
            if(s.getCoins(i)<minc){
                minc=s.getCoins(i);
                minh=i;
            }
        }
        int coins;
        if(maxc%2==0) coins=maxc/2;
        else coins=(maxc/2)+1;
        Move Righteous(maxh,coins,minh,coins-1);
        return Righteous;
    }

private:
    string type;
};