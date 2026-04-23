#include <iostream>
#include <cmath>
using namespace std;

class Polynomial{
protected:
    class Term{
    protected:
        int exponent;
        int coefficient;
        Term *next;
        Term(int exp, int coeff, Term *n): exponent(exp), coefficient(coeff), next(n) {}
        friend class Polynomial;
        friend Polynomial operator + (const Polynomial &p, const Polynomial &q);
        friend Polynomial operator * (const Polynomial &p, const Polynomial &q);
        friend ostream & operator << (ostream &out, const Polynomial &p);
    };
    Term *head;

public:
    Polynomial(): head(nullptr) {}
    Polynomial(const Polynomial &p): head(nullptr) {
        Term *i=p.head;
        for(i=p.head; i!=nullptr; i=i->next){
            Term *t=new Term(i->exponent, i->coefficient, nullptr);
            if(head==nullptr){
                head=t;
                continue;
            }
            Term *h=head;
            while(h->next!=nullptr) h=h->next;
            h->next=t;
        }
    }
    ~Polynomial(){
        Term *p=head;
        while(p!=nullptr){
            Term *q=p;
            p=p->next;
            delete q;
        }
        delete p;
    }
    Polynomial & operator = (const Polynomial &p){
        Term *j=head;
        while(j!=nullptr){
            Term *q=j;
            j=j->next;
            delete q;
        }
        head=nullptr;
        Term *i=p.head;
        for(i=p.head; i!=nullptr; i=i->next){
            Term *t=new Term(i->exponent, i->coefficient, nullptr);
            if(head==nullptr){
                head=t;
                continue;
            }
            Term *h=head;
            while(h->next!=nullptr) h=h->next;
            h->next=t;
        }
        return *this;
    }
    void addTerm(int expon, int coeff){
        Term *t=new Term(expon,coeff,nullptr);
        if(coeff==0){
            delete t;
            return;
        }
        if(head==nullptr){
            head=t;
            head->next=nullptr;
            return;
        }
        if(head->next==nullptr){
            if(head->exponent>expon){
                head->next=t;
                return;
            }
            else if(head->exponent==expon){
                head->coefficient+=coeff;
                if(head->coefficient==0){
                    head=nullptr;
                    return;
                }
                return;
            }
            else{
                t->next=head;
                head=t;
                return;
            }
        }
        Term *i, *j; //Check if there are terms with the same exponent
        j=head;
        i=head->next;
        if(j->exponent==expon){
            j->coefficient+=coeff;
            if(j->coefficient==0){
                head=i;
                delete j;
                return;
            }
            return;
        }
        while(i!=nullptr){
            if(i->exponent==expon){
                i->coefficient+=coeff;
                if(i->coefficient==0){
                    j->next=i->next;
                    delete i;
                    return;
                }
                return;
            }
            else{
                i=i->next;
                j=j->next;
            }
        }
        Term *p, *q; //Sorting
        p=head; q=head->next;
        if(q==nullptr){
            if(p->exponent>expon){
                head->next=t;
                return;
            }
            else{
                t->next=head;
                head=t;
                return;
            };
        }
        else{
            if(expon>p->exponent){
                t->next=p;
                head=t;
                return;
            }
            while(q!=nullptr){
                if(p->exponent>expon && q->exponent<expon){
                    t->next=q;
                    p->next=t;
                    return;
                }
                else{
                    p=p->next;
                    q=q->next;
                }
            }
            p->next=t;
            t->next=nullptr;
            return;
        }
    }
    double evaluate(double x){
        double res=0;
        Term *i;
        i=head;
        while(i!=nullptr){
            res+=(double)i->coefficient*pow(x,i->exponent);
            i=i->next;
        }
        return res;
    }
    friend Polynomial operator * (const Polynomial &p, const Polynomial &q){
        Polynomial final;
        Term *i=p.head;
        Term *j=q.head;
        for(i=p.head; i!=nullptr; i=i->next){
            for(j=q.head; j!=nullptr; j=j->next){
                final.addTerm((int)i->exponent+j->exponent,i->coefficient*j->coefficient);
            }
        }
        return final;
    }
    friend Polynomial operator + (const Polynomial &p, const Polynomial &q){
        Polynomial final;
        Term *i=p.head;
        Term *j=q.head;
        for(i=p.head; i!=nullptr; i=i->next) final.addTerm(i->exponent,i->coefficient);
        for(j=q.head; j!=nullptr; j=j->next) final.addTerm(j->exponent,j->coefficient);
        return final;
    }
    friend ostream & operator << (ostream &out, const Polynomial &p){
        Term *i=p.head;
        int counter=0;
        if(p.head==nullptr){
            out<<0;
            return out;
        }
        while(i!=nullptr){
            if(i->coefficient<0 && counter==0){
                if(i->coefficient==-1){
                    if(i->exponent==0) out<<-1;
                    else if(i->exponent==1) out<<"- x";
                    else out<<"- x^"<<i->exponent;
                    if(i->next!=nullptr){
                        if(i->next->coefficient>0) out<<" + ";
                        else out<<" - ";
                    }
                }
                else{
                    if(i->exponent==0) out<<"- "<<abs(i->coefficient);
                    else if(i->exponent==1) out<<"- "<<abs(i->coefficient)<<"x";
                    else out<<"- "<<abs(i->coefficient)<<"x^"<<i->exponent;
                    if(i->next!=nullptr){
                        if(i->next->coefficient>0) out<<" + ";
                        else out<<" - ";
                    }
                }
                i=i->next;
                counter++;
                continue;
            }
            if(i->coefficient==1 || i->coefficient==-1){
                if(i->exponent==1) out<<"x";
                else if(i->exponent==0) out<<1;
                else out<<"x^"<<i->exponent;
                if(i->next!=nullptr){
                    if(i->next->coefficient>0) out<<" + ";
                    else out<<" - ";
                }
                i=i->next;
                counter++;
                continue;
            }
            if(i->exponent==0){
                out<<abs(i->coefficient);
                if(i->next!=nullptr){
                    if(i->next->coefficient>0) out<<" + ";
                    else out<<" - ";
                }
                i=i->next;
                counter++;
                continue;
            }
            if(i->exponent==1){
                out<<abs(i->coefficient)<<"x";
                if(i->next!=nullptr){
                    if(i->next->coefficient>0) out<<" + ";
                    else out<<" - ";
                }
                i=i->next;
                counter++;
                continue;
            }
            out<<abs(i->coefficient)<<"x^"<<i->exponent;
            if(i->next!=nullptr){
                if(i->next->coefficient>0) out<<" + ";
                else out<<" - ";
            }
            i=i->next;
            counter++;
        }
        return out;
    }
};
