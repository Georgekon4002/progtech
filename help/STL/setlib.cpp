#include <iostream>
#include <set>
#include <algorithm>
using namespace std;

//int main(){
//    set<int> s;
//    while (true) {
//        int x;
//        cin >> x;
//        if (s.find(x) == s.end())
//            s.insert(x);
//        else
//            cout << "You lose, I’ve seen" << x
//                 << "before!" << endl;
//    }
//}

struct elem {
    int number;
    string s;
};

bool operator< (const elem &d1, const elem &d2) {
    return d1.number < d2.number;
}

void set_demo() {
    set<elem> mySet;
    int n;
    elem d;
    cin >> n;
    for (int i=0; i<n; ++i) {
        cin >> d.number >> d.s ;
        mySet.insert(d);
    }
    cout << "mySet contents\n";
    for (auto const & item: mySet) {
        cout << item.number << " " << item.s << endl;
    }
}

void multiset_demo(){
    multiset<elem> mySet;
    int n;
    elem d;
    cin >> n;
    for (int i=0; i<n; ++i) {
        cin >> d.number >> d.s ;
        mySet.insert(d); }
    cout << "mySet initial contents\n";
    for (auto item: mySet ) {
        cout <<"{ "<<item.number<<", "<<item.s<<"} "; }
    // modifying contents
    multiset<elem> myNewSet;
    //If we changed the elements without creating a new Set it wouldn't work because we use const iterators
    for (auto item: mySet )
        myNewSet.insert({item.number * 2, item.s + " upd"});
    mySet = myNewSet;
    myNewSet.clear();
    cout << "\nmySet x2\n";
    for (auto item: mySet) {
        cout <<"{ "<<item.number<<", "<<item.s<<"} "; }
}

int main(){
    set<int> set1= {10, 15, 3, 19, 2, 67, 69, 68};
    for (int i:set1) cout << i << " "; cout << endl;
    set1.insert(11);
    for (int i:set1) cout << i << " "; cout << endl;
    set<int> set2= {70, 8, 81, 5, 10, 69, 67, 31, 3};
    set<int> unionDemo;
    set_union(set1.begin(), set1.end(),
              set2.begin(), set2.end(),
              inserter(unionDemo, unionDemo.begin()));
    for (int i:unionDemo) cout << i << " "; cout << endl;
    set<int> set3= {10, 15, 3, 19, 2, 67, 69, 11, 68};
    set<int> set4= {70, 8, 81, 5, 10, 69, 67, 31, 3};
    set<int> intersectionDemo;
    set_intersection(set3.begin(), set3.end(),
                     set4.begin(), set4.end(),
                     inserter(intersectionDemo,
                              intersectionDemo.begin()));
    for (int i:intersectionDemo) cout << i << " "; cout << endl;
    cout<<includes(set3.begin(), set3.end(), set1.begin(), set1.end())<<endl;
    //set_demo();
    multiset_demo();
}