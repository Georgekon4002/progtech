#include <vector>
#include <iostream>
using namespace std;

//void showvector(vector<int> v) {
//    cout<<"size= "<<v.size()<< " contents= ";
//    vector<int>::iterator it;
//    for (it = v.begin(); it != v.end(); ++it)
//        cout << *it << " ";
//    cout << endl;
//}

struct elem{
    int number;
    string s;
};

void showvector(vector<int> v) {
    cout <<"size= "<<v.size()<<" contents= ";
    for (int d: v) cout << d << " ";
    cout << endl;
}

void vector_demo() {
    vector<elem> myVector;
    int n;
    elem d;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> d.number >> d.s;
        myVector.push_back(d);
    }
    cout << "myVector (std::vector) initial contents\n";
    for (auto item: myVector) {
        cout << item.number << " " << item.s << endl;
    }
    // you need to use reference here
    for (auto &item: myVector) {
        item.number *= 2;
        item.s += " upd";
    }
    cout << "myVector (std::vector) x2\n";
    for (auto item: myVector) {
        cout << item.number << " " << item.s << endl;
    }
}

int main() {
    vector<int> x(100), y(200, 42);
    showvector(x);
    showvector(y);
    cout << y[199] << endl; // 42
    cout << x.size() << endl; // 100
    x.push_back(17);
    cout << x[100] << endl;// 17
    showvector(x);
    cout << x.size() << endl; // 101
    x.pop_back();
    cout << x.size() << endl; // 100
    vector<int> v;
    for (int i=0; i<5; i++) v.push_back(i);
    showvector(v);
    v.push_back(5); showvector(v);
    v.pop_back(); showvector(v);
    v.insert(v.begin()+2,40);
    showvector(v);
    vector<int> r(5,10);
    showvector(r);
    r.resize(8); r[7] = 20;
    showvector(r);
    r.resize(3);
    showvector(r);
    cout << r.max_size();
    cout<<endl;
    vector_demo();
}

