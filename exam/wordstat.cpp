#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
using namespace std;

int main(){
    vector<string> text;
    string word;
    map<char,set<string>> uniques;
    map<char,int> wordcount;
    map<char,string> longest, shortest;
    while(cin>>word){
        char init=word[0];
        if(uniques[init].empty()){
            shortest[init]=word;
        }
        wordcount[init]++;
        uniques[init].insert(word);
        if(longest[init].size()<word.size()) longest[init]=word;
        if(longest[init].size()==word.size()){
            if(longest[init]>word) longest[init]=word;
        }
        if(shortest[init].size()>word.size()) shortest[init]=word;
        if(shortest[init].size()==word.size()){
            if(shortest[init]>word) shortest[init]=word;
        }
    }
    for (const auto& it: uniques) {
        cout << it.first << ": " << wordcount[it.first] << " word(s), "
             << it.second.size() << " unique word(s), longest '" << longest[it.first] << "' and shortest '"
             << shortest[it.first] << "'" << endl;
    }
}