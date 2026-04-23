#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <algorithm>
using namespace std;

class Graph{
public:
    Graph(int v): adj(new list<int>[v]) {this->vertices=v;}
    ~Graph() {delete[] adj;}
    void addEdge(int u, int v){adj[u].push_back(v);}
    bool dfs(int u, vector<int> &path, map<int,bool> &visited, map<int,bool> &stack) const {
        visited[u] = true;
        stack[u] = true;
        list<int>::iterator it;
        for (int v : adj[u]) {
            if (!visited[v] && dfs(v, path, visited, stack)){
                path.push_back(v);
                return true;
            }
            else if (stack[v]) {
                path.push_back(v);
                return true;
            }
        }
        stack[u] = false;
        return false;
    }

    bool cycle(vector<int> &path) const{
        map<int,bool> visited;
        map<int,bool> stack;
        path.clear();
        for(int i=0; i<vertices; i++){
            visited[i]=false;
            stack[i]=false;
        }
        for(int i=0; i<vertices; i++)
            if (!visited[i] && dfs(i,path,visited,stack)){
                if(find(path.begin(), path.end(), i)==path.end()) path.push_back(i);
                reverse(path.begin(), path.end());
                return true;
            }
        return false;
    }

private:
    list<int>* adj;
    int vertices;
};

#ifndef CONTEST
int main(){
    int V, E;
    cin>>V>>E;
    Graph g(V);
    for(int i=0; i<E; ++i){
        int u,v;
        string a;
        cin>>a>>u>>v;
        g.addEdge(u,v);
    }
    vector<int> path;
    bool c=g.cycle(path);
    if(c){
        cout<<"CYCLE: ";
        for(int i=0; i<path.size(); ++i){
            cout<<path[i]<<(i==path.size()-1 ? "\n":" ");
        }
    }
    else{
        cout<<"NO CYCLE"<<endl;
    }
}
#endif