#include <iostream>
using namespace std;

struct person{
    char firstname[20], lastname[30];
    long long int phone;
};

person georgekon;

void call(const person &p){ //Check "person &p" and "const person &p"
    cout<<p.phone<<endl;
    p.phone=6973308429; //When "const person &p" this command is an error
    cout<<p.phone<<endl;
}

int main(){
    georgekon.phone=6970668784;
    call(georgekon);
    cout<<georgekon.phone<<endl;
    return 0;
}