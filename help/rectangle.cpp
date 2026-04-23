#include <iostream>
#include <exception>
using namespace std;

class unreal_rectangle: public runtime_error {
public:
    unreal_rectangle(): runtime_error("exception: invalid rectangle") {};
};

class Rectangle { // The parent-class
protected:
    double a, b;
public:
    Rectangle() : a(0), b(0) {} ;
    Rectangle(double A, double B) {
        try {
            a = A;
            b = B;
            if ((a < 0) || (b < 0)) throw unreal_rectangle();
        }
        catch (unreal_rectangle &e) {
            cout << e.what() << "\n";
            a = a < 0 ? 0 : a;
            b = b < 0 ? 0 : b;
        }
    }
    /*Another implementation of handling this excpetion could be:
     *
     * class negative_length_a : public exception {};
     * class negative_length_b : public exception {};
     * ...
     * Rectangle(double A, double B) {
     *  try {
     *      a = A; b = B;
     *      if (a<0) throw(negative_length_a());
     *      if (b<0) throw(negative_length_b());
     *  }
     *  catch(negative_length_a) { a = -a;}
     *  catch(negative_length_b) { b = -b;}
     * }*/
    double A() {return a;}
    double B() {return b;}
    void setA(double A) { a = A; }
    void setB(double B) { b = B; }
    double perimeter() { return 2*(a+b); }
    double area() { return a*b; }
    void print(ostream &out) {out << "[a=" << a
                                  << " b=" << b << " a=" << area()
                                  << " p=" << perimeter() << "]\n";}
    friend ostream& operator<<(ostream &out, Rectangle r) {
        out << "[a=" << r.a << " b=" << r.b << " a="
            << r.area() << " p=" << r.perimeter() << "]";
        return out; }
};

class Formatting {
protected:
    int lineWidth;
    string lineColor;
public:
    Formatting(): lineWidth(0), lineColor("transparent") {};
    Formatting(int W, string C): lineWidth(W), lineColor(C) {};
    void setColor(string c) { lineColor = c;}
    void setWidth(int w) { lineWidth = w; }
    friend ostream& operator<<(ostream &out, Formatting d) {
        out << "[color="<<d.lineColor<<" width="<< d.lineWidth<<"]";
        return out;
    }
};

class niceRectangle : public Formatting, public Rectangle {
public:
    niceRectangle(): Rectangle(), Formatting() {} ; //Calling parents' constructors
    niceRectangle(double A, double B, int W, string C):
            Rectangle(A, B), Formatting(W, C) {};
    void print(ostream &out ) {
        out <<"(nr) "<< a << " by " << b << ": ar=" << area() << ", per=" << perimeter() //From the Rectangle class
            << ", linecol=" << lineColor << ", linewidth=" << lineWidth << endl; //From the Formatting class
    }
    friend ostream& operator <<(ostream &out,niceRectangle NR) {
        NR.print(out);
        return out;
    }
};

int main(){
    Formatting f1(1,"blue");
    cout << f1 << endl;
    f1.setColor("red");
    cout << f1;

    Rectangle r(3, 10);
    r.print(cout);
    r.setA(15);
    r.print(cout);

    niceRectangle nr;
    nr.print(cout);
    niceRectangle nr2(2, 3, 1, "blue");
    nr2.print(cout);
    cout<<"(nr2) area= "<<nr2.area()<<endl;
    nr2.setA(3);
    cout<<"(nr2) per="<<nr2.perimeter()<<endl;
    Rectangle *rr = &nr2; //A niceRectangle is a Rectangle
    rr->print(cout); //The printing process is done based on the "print" function of the "Rectangle" class
    Formatting *ff = &nr2; //The "Formatting type" pointer ff points to a niceRectangle
    //ff->print(cout); //Print is not a method of the "Formatting" class, so this is an error
    return 0;
}