#include <iostream>
#include <string>
#include <map>
#include <sstream>
using namespace std;

class readable {
private:
    string normalText;
    string phoneticText;
    map<char, string> phoneticMap;
    map<string, char> invPhoneticMap;
    static const string phoneticWords[29];
    string char2phonetic(const char &c);
    string string2phonetic(const string &txt) ;
    char phonetic2char(const string &searchString); // reverse
    string phonetic2string(const string &t) ;
public:
    readable();
    readable(const string & sometext);
    string phonetic(); // getter
    string text(); // getter
    void setPhonetic(const string & pText); // setter
    void setText(const string & nText); // setter
};

const string readable::phoneticWords[29]={
        "alpha", "bravo", "charlie", "delta", "echo", "foxtrot",
        "golf", "hotel", "india", "juliett", "kilo", "lima",
        "mike", "november", "oscar", "papa", "quebec", "romeo",
        "sierra", "tango", "uniform", "victor", "whiskey", "x-ray",
        "yankee", "zulu", " ", "@", "."};

readable::readable(): normalText(""), phoneticText("") {
    for (string word:phoneticWords) {
        phoneticMap[word.front()] = word;
        invPhoneticMap[word] = word.front();
    }
}

readable::readable(const string &sometext): normalText(sometext) {
    for (string word:phoneticWords) {
        phoneticMap[word.front()] = word;
        invPhoneticMap[word] = word.front();
    }
    phoneticText = string2phonetic(sometext);
}

string readable::char2phonetic(const char &c) {
    return phoneticMap.find(c) == phoneticMap.end() ? "?" : phoneticMap[c];
}

string readable::string2phonetic(const string &txt) {
    string result = "";
    for (char cc:txt) result += char2phonetic(cc) + " ";
    return result.substr(0,result.length()-1);
}

char readable::phonetic2char(const string &searchString) {
    auto ipi = invPhoneticMap.find(searchString);
    return ipi == invPhoneticMap.end()? '?' : ipi->second;
}

string readable::phonetic2string(const string &t) {
    string w = "", result = "";
    istringstream stringStream(t);
    while (stringStream >> w) result += phonetic2char(w);
    return result;
}

string readable::phonetic() {return phoneticText;}

string readable::text() {return normalText;}

void readable::setPhonetic(const string &pText) {
    phoneticText = pText;
    normalText = phonetic2string(pText);
}

void readable::setText(const string &nText) {
    normalText = nText;
    phoneticText = string2phonetic(nText);
}

int main(){
    readable myRR("treis laloun kai dyo chorevoun (paroimia)");
    cout << myRR.text() << endl << myRR.phonetic();
}
