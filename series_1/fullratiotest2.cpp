#include <iostream>
#include "fullratio.hpp"
using namespace std;

int main(){
    rational a(1,2);
    rational b(3,4);
    rational c(5,6);
    rational d(8);
    cout<<a+b-c<<endl;
    cout<<a/b<<endl;
    cout<<c*b/a+d<<endl;
    cout<<a<<" "<<b<<" "<<c<<" "<<d<<endl;
}