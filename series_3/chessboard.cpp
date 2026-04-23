#include <iostream>
#include <exception>
#include <iomanip>
using namespace std;

class ChessBoardArray{
protected:
    class Row{
    public:
        Row(ChessBoardArray &a, int i): chessboard(a), row(i) {}
        int & operator [] (int i) const {return chessboard.select(row,i);}

    private:
        ChessBoardArray &chessboard;
        int row;
    };

    class constRow{
    public:
        constRow(const ChessBoardArray &a, int i): chessboard(a), row(i) {}
        int operator [] (int i) const {return chessboard.select(row,i);}

    private:
        const ChessBoardArray &chessboard;
        const int row;
    };

public:
    ChessBoardArray(unsigned size=0, unsigned base=0): s(size), b(base), reals((size*size+1)/2), data(new int[reals]) {}
    ChessBoardArray(const ChessBoardArray &a): s(a.s), b(a.b), reals(a.reals), data(new int[reals]) {
        for(unsigned i=0; i<a.reals; ++i) data[i]=a.data[i];
    }
    ~ChessBoardArray() {delete [] data;}
    ChessBoardArray & operator = (const ChessBoardArray &a){
        delete [] data;
        s=a.s;
        b=a.b;
        reals=a.reals;
        data=new int[reals];
        for(unsigned i=0; i<reals; ++i) data[i]=a.data[i];
        return *this;
    };
    int & select(int i, int j) {return data[loc(i,j)];}
    int select(int i, int j) const {return data[loc(i,j)];}
    const Row operator [] (int i) {return Row(*this,i);}
    const constRow operator [] (int i) const {return constRow(*this,i);}
    friend ostream & operator << (ostream &out, const ChessBoardArray &a){
        for(int i=0; i<a.s; i++){
            for(int j=0; j<a.s; j++){
                out<<setw(4);
                if((i+j)%2==1) out<<0;
                else out<<a.select(i+a.b,j+a.b);
            }
            out<<endl;
        }
        return out;
    };

private:
    unsigned b;
    unsigned s;
    unsigned reals;
    int *data;
    unsigned int loc(int i, int j) const /*throw(out_of_range)*/{
        int di=i-b, dj=j-b;
        if (di<0 || di>=s || dj<0 || dj>=s || (i+j)%2==1) throw out_of_range("invalid index");
        return (di*s+dj)/2;
    }
};