#include <iostream>

using namespace std;

 template <typename T>
 class stack {
 public:
 stack (const int &size) {
     p = new T[size];
     length=size;
     top=0;}

 stack (const stack &s) {
     p = new T[s.length];
     length=s.length;
     for(top=0; top<s.top; top++)
        *(p+top)=*(s.p+top);
     }

 ~stack () {delete [] p;}

 const stack & operator = (const stack &s) {
     delete [] p;
     p = new T[s.length];
     length=s.length;
     for(top=0; top<s.top; top++)
        *(p+top)=*(s.p+top);
        }

 bool empty () {
      return top==0;
      }

 void push (const T &x) {
      *(p+top)=x;
      top++;
      }
 T pop () {
      top=top-1;
      return *(p+top);
      }

 int size () {
      return top;
      }

 friend ostream & operator << (ostream &out, const stack &s) {
        out << "[";
       if(s.top!=0) {out << *(s.p);
            for(int i=1; i<s.top; i++)
                out << ", " << *(s.p+i);};
       out << "]";
      return out;
      }

 private:
  T *p;
  int length, top;
 };
