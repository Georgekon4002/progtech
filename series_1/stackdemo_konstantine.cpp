#include <iostream>
using namespace std;

template <typename T>
class stack {
public:
    stack (int size) {
        table = new T [size];
        top = - 1;
        capacity = size;
    }

    stack (const stack &s) {
        capacity = s.capacity;
        top = s.top;
        table = new T [capacity];
        for (int i = 0; i <= s.top; i++) {
            table [i] = s.table [i];
        }
    }

    ~stack() {
        delete [] table;
    }

    const stack & operator = (const stack &s) {
        if (this == &s) {
            return *this;
        }
        delete [] table;
        top = s.top;
        capacity = s.capacity;
        table = new T [capacity];
        for (int i = 0; i <= s.top; i++) {
            table [i] = s.table [i];
        }
        return *this;
    }

    bool empty () {
            return top == -1;
    }

    void push (const T &x) {
            table [++top] = x;
    }

    T pop () {
        return table [top--];
    }

    int size () {
            return (top + 1);
    }

    friend ostream & operator << (ostream &out, const stack &s) {
        if (s.top == -1) {
            out << "[]";
            return out;
        }
        out << "[";
        for (int i = 0; i <= s.top; i++) {
            if (i != s.top) {
                out << s.table[i] << ", ";
            }
            else {
                out << s.table [i] << "]";
            }
        }
        return out;
    }

private:
    T* table;
    int top;
    int capacity;
};

