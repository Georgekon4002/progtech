#include <array>
#include <iostream>
using namespace std;

int main(){
    array<int,10> a;
    for (int i=0; i<a.size(); i++) a.at(i) = i * 10;
    for (int i=0; i<a.size(); i++) cout << a.at(i) << " ";
    for (int d:a) cout << d << " ";
    array<array<int, 10>, 10> b;
    for (int i=0; i<10; i++)
        for (int j=0; j<10; j++) b[i][j] = i + j;
    for (array<int,10> line:b) {
        for (int d: line) cout << d << "\t";
        cout << endl;
    }
}