#include <iostream>
#include <list>
#include <queue>
using namespace std;

class Graph {
public:
    Graph(int n);
    void addEdge(int u, int v);
    bool hasEdge(int u, int v) const;
    int vertices() const;
    const list<int> & edges(int u) const;
};

enum state { UNVISITED, VISITED, EXPLORED };

void bfs_help(int u, const Graph &g,vector<int> &p, vector<state> &status) {
    queue<int> Q;
    status[u] = VISITED;
    Q.push(u);
    while(!Q.empty()) {
        int u = Q.front();
        Q.pop();
        for(int v: g.edges(u))
            if(status[v] == UNVISITED) {
                status[v] = VISITED;
                p[v]= u;
                Q.push(v);
            }
        status[u] = EXPLORED;
    }
}

void bfs(const Graph &g, vector<int> &p) {
    int N = g.vertices();
    vector<state> status(N);
    for(int u = 0; u < N; ++u) {
        p[u] = -1; status[u] = UNVISITED;
    }
    for(int u = 0; u < N; ++u)
        if(status[u] == UNVISITED) bfs_help(u, g, p, status);
}

void dfs_help(int u, int &time, const Graph &g, vector<int> &p, vector<int> &a, vector<int> &t, vector<state> &status){
    status[u]=EXPLORED;
    a[u]=++time;
    for(int v:g.edges(u)){
        if(status[v]==UNVISITED){
            p[v]=u;
            dfs_help(v,time,g,p,a,t,status);
        }
    }
    status[u]=VISITED;
    t[u]=++time;
}

void dfs(const Graph &g, vector<int> &p, vector<int> &a, vector<int> &t){
    int N=g.vertices();
    vector<state> status(N);
    for(int u=0; u<N; ++u){
        p[u]=-1;
        status[u]=UNVISITED;
    }
    int time=0;
    for(int u=0; u<N; ++u){
        if(status[u]==UNVISITED){
            dfs_help(u,time,g,p,a,t,status);
        }
    }
}
