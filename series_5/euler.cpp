#include <iostream>
#include <map>
#include <vector>
using namespace std;

class nonDirected {
public:
    nonDirected(): adj({}) {}

    int size() {
        return adj.size();
    }

    void addEdge(int f, int t) {
        if(f==t) adj[f].push_back(t);
        else{
            adj[f].push_back(t);
            adj[t].push_back(f);
        }
    }

    vector<int> neighbours(const int & n) {
        if (adj[n].size()) return adj[n];
        adj.erase(n);
        return {};
    }

private:
    map<int,vector<int>> adj;
};

int main() {
    int N,M;
    int u,v,U,V;
    int vertices=0;
    int oddcount=0;
    bool cycle;
    bool path;
    cin>>N>>M;
    nonDirected g;
    for(int i=0; i<M; i++){
        cin>>u>>v;
        g.addEdge(u,v);
    }
    for(int i=0; i<N; i++){
        for(auto it:g.neighbours(i)) vertices++;
        if(vertices%2==0){
            cycle=true;
            vertices=0;
            continue;
        }
        else{
            cycle=false;
            vertices=0;
            break;
        }
    }
    if(cycle){
        cout<<"CYCLE"<<endl;
        return 0;
    }
    for(int i=0; i<N; i++){
        for(auto it:g.neighbours(i)) vertices++;
        if(vertices%2==0){
            vertices=0;
            continue;
        }
        if(vertices%2==1 && oddcount<2){
            path=true;
            if(oddcount==0){
                U=i; oddcount++;
            }
            else if(oddcount==1){
                V=i; oddcount++;
            }
            vertices=0;
            continue;
        }
        else{
            path=false;
            break;
        }
    }
    if (path){
        cout<<"PATH "<<U<<" "<<V<<endl;
        return 0;
    }
    cout<<"IMPOSSIBLE"<<endl;
    return 0;
}