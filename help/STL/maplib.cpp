#include <map>
#include <iostream>
using namespace std;

int fib(int n) {
    return n < 2 ? n : fib(n-1) + fib(n-2);
}
int memo_fib(int n) {
    static map<int, int> cache;
// Αν είναι εύκολο, τελείωνε!
    if (n < 2) return n;
// Αν υπάρχει ήδη, μην το υπολογίσεις.
    map<int, int>::iterator p = cache.find(n);
    if (p != cache.end()) return p->second;
// Αλλιώς υπολόγισε και αποθήκευσέ το.
    int v = memo_fib(n-1) + memo_fib(n-2);
    cache[n] = v; return v;
}

int main(){
    map<int, string> m1;
    m1.insert(make_pair(1, "one"));
    m1.insert(make_pair(2, "two"));
    m1.insert(make_pair(3, "three"));
    int x;
    cout<< "what? "; cin >> x;
    map<int, string>::iterator p;
    p = m1.find(x);
    if (p != m1.end())
        cout << p->second << endl;
    map<int, string> m2;
    m2[1] ="one";
    m2[2] ="two";
    m2[3] ="three";
    int y;
    cin >> y;
    if (!m2[y].empty())
        cout << m2[y] << endl;
    for (y=0; y<5; y++)
        cout << y << " -> ("<<m2[y] <<")"<<endl;
    map<string, string> m;
    string en[] = {"one", "two", "three", "four"};
    string it[] = {"uno", "due", "tre", "quattro"};
    for (int i=0; i<4; i++)
        m[en[i]] = it[i];
    for (string n:en)
        cout << n << " -> (" << m[n] <<")" <<endl;
    cout<<memo_fib(2)<<endl;
    cout<<memo_fib(5)<<endl;
    cout<<memo_fib(16)<<endl;
    cout<<fib(16)<<endl;
}