#include <iostream>
#include <map>
#include <sstream>
#include <string>
using namespace std;

const string phoneticWords[] = {"alpha", "bravo", "charlie",
                                "delta", "echo", "foxtrot",
                                "golf", "hotel", "india",
                                "juliett", "kilo", "lima",
                                "mike", "november", "oscar",
                                "papa", "quebec", "romeo",
                                "sierra", "tango", "uniform",
                                "victor", "whiskey", "x-ray",
                                "yankee", "zulu",
                                " ", "@", "."};

string char2phonetic(const char &c){
    map<char,string> phonetic;
    for(string i:phoneticWords) phonetic[i.front()]=i;
    if(phonetic.find(c)==phonetic.end()) return "?";
    return phonetic[c];
};

char phonetic2char(const string &p){
    map<string,char> alphabet;
    for(string i:phoneticWords) alphabet[i]=i.front();
    map<string,char>::iterator it;
    it=alphabet.find(p);
    if(it==alphabet.end()) return '?';
    return it->second;
};

//string string2phonetic(const string & ss) {
//string result = "";
//for (char cc:ss) result += char2phonetic(cc) + " ";
//return result.substr(0,result.length()-1);
//}

//MEMOIZATION
string string2phonetic(const string &s){
    map<string, string> cache;
    map<string,string>::iterator it;
    it=cache.find(s);
    if(it!=cache.end()) return it->second;
    string str="";
    for(char c:str) str+=char2phonetic(c)+" ";
    cache[s]=str;
    return str;
};

string phonetic2word (const string &p) {
    string result = "";
    string oneWord;
    istringstream stringStream(p);
    while (stringStream >> oneWord)
        result += phonetic2char(oneWord);
    return result;
}