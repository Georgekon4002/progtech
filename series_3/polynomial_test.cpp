#include "polynomial.cpp"

int main(){
    Polynomial p;
    p.addTerm(1,3);
    p.addTerm(2,1);
    p.addTerm(0,-1);
    cout<<p<<endl;
    Polynomial q(p);
    q.addTerm(1,-3);
    cout<<"P(x)= "<<p<<endl;
    cout<<"P(1)= "<<p.evaluate(1)<<endl;
    cout<<"Q(x)= "<<q<<endl;
    cout<<"Q(1)= "<<q.evaluate(1)<<endl;
    cout<<"(P+Q)(x)= "<<p+q<<endl;
    cout<<"(P*Q)(x)= "<<p*q<<endl;
}