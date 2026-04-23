#include <iostream>
#include <string>
using namespace std;

//NICKIE'S
// int main(int argc, char *argv[]) { //./a.out int < string.cpp
//    string word(argv[1]);
//    string line;
//    int line_number = 1;
//    while (getline(cin, line)) {
//        if (line.find(word) != string::npos) cout << line_number << ": " << line << endl;
//        line_number++;
//    }
//}

int main(){
    string s = "to be, or not to be? that is the question!";
    string q = s;
    cout << q << endl;
    q += " _W.Shakespeare!";
    cout << q << endl;
    cout<<"s.size="<<s.size()<<" length="<<s.length()<<endl;
    cout << s[1] << endl;
    cout << s.substr(3, 2) << endl;
    s.replace(21,4,"THAT");
    cout << s << endl;
    s.insert(28, " indeed");
    cout << s << endl;
    int w = s.find("indeed",0);
    cout << w << endl;
    w = s.find("really",0);
    cout << w << endl;
    cout << s.data() << endl;
    w = s.find("o");
    int x = s.rfind("o");
    cout << w << " " << x << endl;
}