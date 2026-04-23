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
            adj[f].push_back(t); // symmetrical
            adj[t].push_back(f);
        }
    }

    void print() {
        for (auto const & vertex:adj) {
            cout << endl << "[" << vertex.first << "]";
            for (auto adjV:vertex.second)
                cout << " -> " << adjV;
        }
    }

    vector<int> neighbours(const int & n) { // return the neighbours
        if (adj[n].size()) return adj[n]; // αν το στοιχείο υπάρχει, έχει μέγεθος !=0, οπότε απλά το επιστρέφουμε
        adj.erase(n); // αν το στοιχείο δεν υπάρχει, θα δημιουργηθεί, αλλά αυτό δε μας χρειάζεται.
        return {};
    }

private:
    map<int,vector<int>> adj;
};

int main() {
    nonDirected sg;
    sg.addEdge(1,2);
    sg.addEdge(1, 2);
    sg.addEdge(2, 3);
    sg.addEdge(3, 4);
    sg.addEdge(3, 5);
    sg.addEdge(4, 6);
    sg.print();
    cout<<endl<<"n of vertices = "<<sg.size();

    cout << "\nNeighbours of 1\n";
    for (auto nn:sg.neighbours(1))
        cout << nn << "->";
    cout << endl;

    cout << "\nNeighbours of 5\n";
    for (auto nn:sg.neighbours(5))
        cout << nn << "->";
    cout << endl;

    return 0;
}

