#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>
class Array{
public:
    Array(unsigned n = 0, int b = 0): data(new T[n]), base(b), length(n) {}
    Array(const Array &a): data(new T[a.length]), base(a.base), length(a.length) {
        for (unsigned i = 0; i < length; ++i)
            data[i] = a.data[i];
    };
    ~Array(){delete [] data;}
    Array & operator=(const Array &a){
        delete [] data;
        base = a.base;
        length = a.length;
        data = new T[length];
        for (unsigned i = 0; i < length; ++i)
            data[i] = a.data[i];
        return *this;
    }
    T & operator[](int i) {return data[loc(i)];}
    const T & operator[](int i) const {return data[loc(i)];}

protected:
    T *data;
    int base;
    unsigned length;
    unsigned loc(int i) const /*throw(out_of_range)*/{
        int di = i - base; //Δίνει τη θέση του στοιχείου από το ΑΤΔ (αρίθμηση από 1) σε ένα ΣΤΔ (αρίθμηση από 0)
        if (di < 0 || di >= length)
            throw out_of_range("invalid index");
        return di;
    }
};

template <typename T>
class Array2D {

    class Row {
    public:
        Row(Array2D &a, int i): array2D(a), row(i) {}
        T & operator[](int i) const {return array2D.select(row, i);}
    private:
        Array2D &array2D;
        int row;
    };

    class ConstRow {
    public:
        ConstRow(const Array2D &a, int i): array2D(a), row(i) {}
        const T & operator[](int i) const {return array2D.select(row, i);}
    private:
        const Array2D &array2D;
        int row;
    };

public:
    Array2D(unsigned n = 0, unsigned m = 0, int bi = 0, int bj = 0): data(new T[n * m]), baseRow(bi), baseCol(bj), numRows(n), numCols(m) {}
    Array2D(const Array2D &a): data(new T[a.numRows * a.numCols]), baseRow(a.baseRow), baseCol(a.baseCol), numRows(a.numRows), numCols(a.numCols) {
        for (unsigned i = 0; i < numRows * numCols; ++i) data[i] = a.data[i];
    }
    ~Array2D() {delete [] data;}
    Array2D & operator=(const Array2D &a){
        delete [] data;
        baseRow = a.baseRow;
        baseCol = a.baseCol;
        numRows = a.numRows;
        numCols = a.numCols;
        data = new T[numRows * numCols];
        for (unsigned i = 0; i < numRows * numCols; ++i) data[i] = a.data[i];
        return *this;
    }
    T & select(int i, int j) {return data[loc(i, j)];}
    const T & select(int i, int j) const {return data[loc(i, j)];}
    Row operator [] (int i) {return Row(*this, i);}
    ConstRow operator[](int i) const {return ConstRow(*this, i);}
protected:
    T *data;
    int baseRow, baseCol;
    unsigned numRows, numCols;
    unsigned loc(int i, int j) const /*throw(out_of_range)*/ {
        int di = i - baseRow, dj = j - baseCol;
        if (di < 0 || di >= numRows || dj < 0 || dj >= numCols) throw out_of_range("invalid index");
        return di * numCols + dj;
    }
};

int main(){
    Array2D<int> a(5,5,1,1);
    a[1][1]=42;
    a[1][2]=3;
    a[2][3]=17;
    for(int i=1; i<=5; ++i) {
        for (int j=1; j<=5; ++j) cout << " " << a[i][j];
        cout << endl;
    }
    return 0;
}