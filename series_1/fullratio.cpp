#include <iostream>
#ifndef CONTEST
#include "fullratio.hpp"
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

rational::rational(int n, int d): nom(n), den(d) { //Construct
    int divh=rational::gcd(n,d);
    nom=n/divh;
    den=d/divh;
    if((nom<0 && den<0) || (nom>=0 && den<0)){
        nom=-1*nom;
        den=-1*den;
    }
}

rational operator + (const rational &x, const rational &y){
    int nnom=(x.nom*y.den)+(y.nom*x.den);
    int nden=y.den*x.den;
    int divh=rational::gcd(nnom,nden);
    nnom=nnom/divh;
    nden=nden/divh;
    rational res(nnom,nden);
    return res;
}

rational operator - (const rational &x, const rational &y){
    int nnom=(x.nom*y.den)-(y.nom*x.den);
    int nden=y.den*x.den;
    int divh=rational::gcd(nnom,nden);
    nnom=nnom/divh;
    nden=nden/divh;
    rational res(nnom,nden);
    return res;
}

rational operator * (const rational &x, const rational &y){
    int nnom=x.nom*y.nom;
    int nden=y.den*x.den;
    int divh=rational::gcd(nnom,nden);
    nnom=nnom/divh;
    nden=nden/divh;
    rational res(nnom,nden);
    return res;
}

rational operator / (const rational &x, const rational &y){
    int nnom=x.nom*y.den;
    int nden=y.nom*x.den;
    int divh=rational::gcd(nnom,nden);
    nnom=nnom/divh;
    nden=nden/divh;
    rational res(nnom,nden);
    return res;
}

std::ostream& operator << (std::ostream &out, const rational &x){
    out<<x.nom<<"/"<<x.den;
    return out;
}