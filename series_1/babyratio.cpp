#ifndef CONTEST
#include "babyratio.hpp"
#endif
using namespace std;

int rational::gcd(int a, int b){
    if(a<0) a=-1*a;
    if(b<0) b=-1*b;
    while (a>0 && b>0) {
        if (a>b) a %= b;
        else b%=a;
    }
    return a+b;
}

rational::rational(int n, int d) {
    int divh=gcd(n,d);
    nom=n/divh;
    den=d/divh;
    if((nom<0 && den<0) || (nom>=0 && den<0)){
        nom=-1*nom;
        den=-1*den;
    }
}

rational rational::add(rational r){
    int nnom,nden;
    nnom=(nom*r.den)+(r.nom*den);
    nden=den*r.den;
    int divh=gcd(nnom,nden);
    nnom=nnom/divh;
    nden=nden/divh;
    rational res(nnom,nden);
    return res;
}

rational rational::sub(rational r){
    int nnom,nden;
    nnom=(nom*r.den)-(r.nom*den);
    nden=den*r.den;
    int divh=gcd(nnom,nden);
    nnom=nnom/divh;
    nden=nden/divh;
    rational res(nnom,nden);
    return res;
}

rational rational::mul(rational r){
    int nnom,nden;
    nnom=nom*r.nom;
    nden=den*r.den;
    int divh=gcd(nnom,nden);
    nnom=nnom/divh;
    nden=nden/divh;
    rational res(nnom,nden);
    return res;
}

rational rational::div(rational r){
    int nnom,nden;
    nnom=nom*r.den;
    nden=den*r.nom;
    int divh=gcd(nnom,nden);
    nnom=nnom/divh;
    nden=nden/divh;
    rational res(nnom,nden);
    return res;
}

void rational::print(){
    cout<<nom<<"/"<<den;
}