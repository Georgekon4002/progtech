#include <iostream>
using namespace std;

template <typename T>
class stack{
public:
    stack(int size): height(size), data(new T[size]), current(0) {}
    stack(const stack &s): height(s.height), data(new T[s.height]), current(s.current) {
        for(int i=0; i<current; i++){
            data[i]=s.data[i];
        }
    }
    ~stack() {
        delete []data;
    }

    const stack &operator = (const stack &s){
        delete []data;
        height=s.height;
        current=s.current;
        data=new T[height];
        for(int i=0; i<current; i++){
            data[i]=s.data[i];
        }
        return *this;
    }

    bool empty(){
        return current==0;
    }

    void push(const T &x){
        data[current]=x;
        current++;
    }

    T pop(){
        T result=data[current-1];
        current--;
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
    int height;
    int current;
};