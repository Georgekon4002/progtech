#include <iostream>
using namespace std;

const int N=15;
void arraysandpointers() {
    int a[N] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140 };
    cout << "a= " << a << endl;
    for (int i=0; i<N; i++){
        cout<<"&a["<<i<<"]= "<<&a[i]<<" a["<<i<<"]= "<<a[i]<<endl;}
    int *p;
    p = &a[1];
    cout << "p= " << p << endl;
    cout << "*p= "<< *p << endl;
    cout << "*(p+2)= "<< *(p+2) << endl;
    cout << "p[2]= " << p[2] << endl;
    cout <<"*(p-1)=" << *(p-1) << endl;
    cout <<"p[-1]= " << p[-1] << endl;
    int *q = &a[4];
    cout << "q= " << q << endl;
    cout << "q-p=" << q - p << endl;
    p++;
    cout << "p= " << p << " *p= " << *p <<endl;
    q -= 4;
    cout << "q= " << q << " *q= " << *q << endl;
}

int main(){
    arraysandpointers();
    return 0;
}