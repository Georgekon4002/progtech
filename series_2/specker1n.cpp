#include <iostream>
#include <stdexcept>
using namespace std;

class Move{
public:
    Move(int sh, int sc, int th, int tc): sheap(sh), theap(th), scoins(sc), tcoins(tc) {}
    int getSource() const {return sheap;}
    int getSourceCoins() const {return scoins;}
    int getTarget() const {return theap;}
    int getTargetCoins() const {return tcoins;}
    friend ostream &operator << (ostream &out, const Move &move){
        out<<"takes "<<move.scoins<<" coins from heap "<<move.sheap<<" and puts ";
        if(move.tcoins!=0){
            out<<move.tcoins<<" coins to heap "<<move.theap;
        }
        else out<<"nothing";
        return out;
    };

private:
    int sheap, scoins, theap, tcoins;
};

class State{
public:
    State(int h, const int c[], int n){
        maxHeaps=h;
        maxPlayers=n;
        playing=0;
        coins=new int[maxHeaps];
        for(int i=0; i<maxHeaps; i++){
            coins[i]=c[i];
        }
    };
    ~State() {delete[] coins;};
    void next(const Move& move) /*throw(logic_error)*/{
        if(move.getSource()<0 || move.getSource()>=maxHeaps || move.getTarget()<0 || move.getTarget()>=maxHeaps) throw logic_error("Invalid heap");
        else if(move.getSourceCoins()>coins[move.getSource()]) throw logic_error("Not enough coins on the heap");
        else if(move.getTargetCoins()>=move.getSourceCoins()) throw logic_error("Not enough available coins");
        else if(move.getTargetCoins()<0) throw logic_error("There's no such thing as negative coins...");
        else if(move.getSourceCoins()<1) throw logic_error("You have to take at least one coin");
        else{
            coins[move.getSource()]-=move.getSourceCoins();
            coins[move.getTarget()]+=move.getTargetCoins();
        }
        if(playing==maxPlayers-1) playing=0;
        else playing++;
    };
    bool winning() const{
        for(int i=0; i<maxHeaps; i++){
            if(getCoins(i)==0) continue;
            else return false;
        }
        return true;
    };
    int getHeaps() const {return maxHeaps;}
    int getCoins(int h) const /*throw(logic_error)*/{
        if(h<0 || h>=maxHeaps) throw logic_error("invalid heap");
        else return coins[h];
    };
    int getPlayers() const {return maxPlayers;}
    int getPlaying() const {return playing;}
    friend ostream &operator << (ostream &out, const State& state){
        if(state.getHeaps()==1){out<<state.getCoins(0)<<" ";}
        else {
            for(int i = 0; i<state.getHeaps()-1; i++){
                out<<state.getCoins(i)<<", ";
            }
            out<<state.getCoins(state.getHeaps()-1)<<" ";
        }
        out<<"with "<<state.getPlaying()<<"/"<<state.getPlayers()<<" playing next";
        return out;
    };

private:
    int maxHeaps, maxPlayers, playing;
    int *coins;
};