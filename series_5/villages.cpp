#include <iostream>
#include <vector>
using namespace std;

class UnionFind{
public:
    UnionFind(int V){
        parent.resize(V+1);
        rank.resize(V,0);
        vertices=V;
        for(int i=0; i<V+1; i++){
            parent[i]=i;
        }
    }
    int find(int x) {
        if (parent[x]!=x){
            parent[x]=find(parent[x]);
        }
        return parent[x];
    }
    void Union(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) {
            return;
        }
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        }
        else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        }
        else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
    int groups(UnionFind &uf){
        int count = 0;
        for (int i=1; i<=uf.vertices; i++) {
            if (uf.find(i)==i) {
                count++;
            }
        }
        return count;
    }

private:
    vector<int> parent;
    vector<int> rank;
    int vertices;
};

int main(){
    int N,M,K;
    int A,B;
    cin>>N>>M>>K;
    UnionFind villages(N);
    for(int i=0; i<M; i++){
        cin>>A>>B;
        villages.Union(A,B);
    }
    int groups_init=villages.groups(villages);
    if(K==0){
        cout<<groups_init<<endl;
        return 0;
    }
    else if(K>=groups_init-1 || groups_init==1){
        cout<<"1"<<endl;
        return 0;
    }
    else{
        cout<<groups_init-K<<endl;
    }
}