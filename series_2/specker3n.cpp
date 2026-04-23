#include "specker2n.cpp"
using namespace std;

class Game{
public:
    Game(int heaps, int players): maxHeaps(heaps), maxPlayers(players), HeapCoins(new int[maxHeaps]), Players(new Player*[maxPlayers]) {}
    ~Game(){
        delete[] HeapCoins;
        delete[] Players;
    };
    void addHeap(int coins) /*throw(logic_error)*/{
        if(currHeap==maxHeaps) throw logic_error("No more heaps can be added");
        else{
            HeapCoins[currHeap]=coins;
            currHeap++;
        }
    };
    void addPlayer(Player *player) /*throw(logic_error)*/{
        if(currPlayer==maxPlayers) throw logic_error("No more players can be added");
        else{
            Players[currPlayer]=player;
            currPlayer++;
        }
    };
    void play(ostream&out) /*throw(logic_error)*/{
        State s(maxHeaps, HeapCoins, maxPlayers);
        out<<"State: "<<s<<endl;
        while(!s.winning()){
            Move m=Players[s.getPlaying()]->play(s);
            out<<*Players[s.getPlaying()]<<" "<<m<<endl;
            s.next(m);
            out<<"State: "<<s<<endl;
        }
        if(s.getPlaying()==0) out<<*Players[maxPlayers-1]<<" wins"<<endl;
        else out<<*Players[s.getPlaying()-1]<<" wins"<<endl;
    };
    int getPlayers() const {return maxPlayers;}
    const Player *getPlayer(int p) const /*throw(logic_error)*/{
        if(p<0 || p>=maxPlayers) throw logic_error("Invalid player");
        else return Players[p];
    };

private:
    int maxHeaps, maxPlayers, currHeap=0, currPlayer=0;
    int *HeapCoins;
    Player **Players;
};
