#include <iostream>
#include <fstream>
#include <exception>
using namespace std;

int main() {
    char c;
    ifstream inFile;
    ofstream outFile;
    try {
        inFile.open("lala_in.txt");
        outFile.open("lala_out.txt");
        if (inFile.fail()) throw "cannot open 'lala_in.txt'";
        inFile >> c;
        while (inFile.good()) {
            cout << c;
            outFile << c;
            inFile >> c;
            if (inFile.fail()){
                inFile.close();
                outFile.close();
                throw "file error";
            }
        }
    }
    catch(const char *e) {
        cout << "file error: " << e << endl;
    }
}