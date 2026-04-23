#include <iostream>
using namespace std;

template <typename T>
class stack{
public:
    stack(int size): height(size), head(nullptr), data(new T[size]), current(0) {}
    stack(const stack &s): height(s.height), head(s.head), data(new T[s.height]), current(s.current) {
        for(int i=0; i<height; i++){
            data[i]=s.data[i];
        }
    }
    ~stack() {
        if(head!=nullptr) {
            delete head; head=nullptr;
            delete []data; data=nullptr;
        }
    }

    const stack &operator = (const stack &s){
        height=s.height;
        head=s.head;
        current=s.current;
        for(int i=0; i<height; i++){
            data[i]=s.data[i];
        }
        return *this;
    }

    bool empty(){
        if(current==0 || head==nullptr) return true;
    }

    void push(const T &x){
        data[current]=x;
        head=&data[current];
        current++;
    }

    T pop(){
        T result=data[current-1];
        if(current>=1) {
            head=&data[current-2];
            current--;
        }
        else head=nullptr;
        return result;
    }

    int size() {return current;}

    friend ostream& operator << (ostream &out, const stack &s){
        out<<"[";
        if(s.current==0){out<<"]"; return out;}
        for(int i=0; i<s.current-1; i++){
            out<<s.data[i]<<", ";
        }
        out<<s.data[s.current-1];
        out<<"]";
        return out;
    }

private:
    T* data;
    T* head;
    int height;
    int current;
};

#ifndef CONTEST
int main(){
    stack<int> s(10);
    cout<<"s is empty: "<<s<<endl;
    s.push(42);
    cout<<"s has one element: "<<s<<endl;
    s.push(17);
    s.push(34);
    cout<<"s has more elements: "<<s<< endl;
    cout<<"How many? "<<s.size()<< endl;
    stack<int> t(5);
    t.push(7);
    cout<<"t: "<<t<<endl;
    t = s;
    cout<<"popping from s: "<<s.pop()<<endl;
    s.push(8);
    stack<int> a(s);
    t.push(99);
    a.push(77);
    cout<<"s: "<<s<<endl;
    cout<<"t: "<<t<<endl;
    cout<<"a: "<<a<<endl;
    stack<double> c(4);
    c.push(3.14);
    c.push(1.414);
    cout<<"c contains doubles "<<c<<endl;
    stack<char> k(4);
    k.push('$');
    cout<<"k contains a character "<<k<<endl;
}
#endif