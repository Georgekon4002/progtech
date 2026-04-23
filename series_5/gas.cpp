#include <iostream>
#include <vector>
#include <map>
#include <tuple>
#include <utility>
#include <algorithm>
using namespace std;

class nonDirected {
public:
    nonDirected(int n): adj({}), vertices(n) {}

    int size() {
        return adj.size();
    }

    void addEdge(int f, int t, int l) {
        if(f==t) adj[f].push_back(make_pair(t,l));
        else{
            adj[f].push_back(make_pair(t,l));
            adj[t].push_back(make_pair(f,l));
        }
    }

    vector<pair<int,int>> neighbours(const int &n){
        if(adj[n].size()) return adj[n];
        return {};
    }

    bool recursive_route(const int &a, const int &b, const int &c, vector<pair<int,int>> &path, map<int,bool> &visited){
        visited[a]=true;
        vector<pair<int,int>> neighbouring=neighbours(a);
        for(auto ne:neighbouring){
            if(ne.second>c) continue;
            if(ne.first==b){
                path.push_back(make_pair(ne.first,ne.second));
                return true;
            }
            if(!visited[ne.first]){
                if(recursive_route(ne.first,b,c,path,visited)){
                    path.push_back(make_pair(ne.first,ne.second));
                    return true;
                }
            }
        }
        path.clear();
        return false;
    }

    bool route(const int &a, const int &b, const int &c, vector<pair<int,int>> &path){
        vector<pair<int,int>> neighbouring=neighbours(a);
        map<int,bool> visited;
        for(int i=0; i<vertices; i++){
            visited[i]=false;
        }
        visited[a]=true;
        for(auto it:neighbouring) {
            if(it.second>c) continue;
            if (!visited[it.first]){
                if(it.first==b){
                    path.push_back(make_pair(it.first,it.second));
                    return true;
                }
                if(recursive_route(it.first, b, c, path, visited)) {
                    path.push_back(make_pair(it.first, it.second));
                    return true;
                }
            }
        }
        return false;
    }

    int traverse(vector<pair<int,int>> &path, const int &c){
        int refills=1;
        int deposit=c;
        for(auto pa:path){
            if(deposit>=pa.second) deposit-=pa.second;
            else if(deposit<pa.second){
                refills++;
                deposit=c-pa.second;
            }
        }
        return refills;
    }

private:
    map<int,vector<pair<int,int>>> adj;
    int vertices;
};

int main(){
    int N,M;
    int U,V,L;
    int Q;
    int A,B,C;
    vector<tuple<int,int,int>> questions;
    vector<pair<int,int>> path;
    cin>>N>>M;
    nonDirected routes(N);
    for(int i=0; i<M; i++){
        cin>>U>>V>>L;
        routes.addEdge(U,V,L);
    }
    cin>>Q;
    for(int i=0; i<Q; i++){
        cin>>A>>B>>C;
        questions.push_back(make_tuple(A,B,C));
    }
    for(auto it:questions){
        path.clear();
        if(routes.route(get<0>(it),get<1>(it),get<2>(it),path)){
            reverse(path.begin(),path.end());
            cout<<"POSSIBLE: "<<routes.traverse(path,get<2>(it))<<" fill(s), ";
            cout<<get<0>(it)<<" ";
            for(auto pa:path){
                cout<<pa.first<<" ";
            }
            cout<<endl;
        }
        else{
            cout<<"IMPOSSIBLE"<<endl;
        }
    }
}