#include <list>
#include <iostream>
using namespace std;

void showlist(list<int> l) {
    list<int>::iterator it;
    cout << "size= " << l.size() << " contents= ";
    for (it = l.begin(); it!= l.end(); ++it) cout << *it << " ";
    cout << endl;
}

int main(){
    list<int> a; //C++ 11 Iterators
    for (int x : a) cout << x << endl;
    for (int &x : a) x = 42;
    for (const int &x : a) cout << x << endl;
    list<int> l;
    for (int i=1; i<5; i++) l.push_back(i);
    for (int i=0; i<5; i++) l.push_front(-i);
    showlist(l);
    for (int i=1; i<5; i++) {
        cout << l.front() << " " << l.back() << " ";
        l.pop_front(); l.pop_back();
    }
    showlist(l);
    l.reverse();
    showlist(l);
    l.sort();
    showlist(l);
    l.push_back(5);
    showlist(l);
    l.unique();
    showlist(l);

    list<int> p;
    for(int i=0; i<10; i++) if(i%2==0) p.push_front(i); else l.push_back(i);
    for(int i=0; !p.empty(); ++i) { //Printing without iterators. NOT SUGGESTED!
        if(i%2==0){
            cout<<p.back()<<endl;
            p.pop_back();
        }
        else{
            cout<<p.front()<<endl;
            p.pop_front();
        }
    }
}
