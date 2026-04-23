#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int N,D;
    int d;
    int maxwords=0;
    int largestdig;
    int commons=0;
    bool same=false;
    string w;
    map<int,vector<string>> dict;
    vector<string> commonwords;
    map<string,int> count;

    cin>>N>>D;
    for(int i=0; i<N; i++){
        cin>>d>>w;
        for(const auto& it:dict[d]){
            if(it==w){
                same=true;
                break;
            }
        }
        if(same){
            same=false;
            continue;
        }
        dict[d].push_back(w);
        count[w]++;
    }
    for(const auto& it:dict){
        if(it.second.size()>maxwords){
            maxwords=it.second.size();
            largestdig=it.first;
        }
    }
    cout<<"largest dictionary is "<<largestdig<<" with "<<maxwords<<" word(s)"<<endl;
    for(const auto& it:count) {
        if (it.second == D) {
            commonwords.push_back(it.first);
            commons++;
        }
    }
    vector<string>::iterator c;
    sort(commonwords.begin(),commonwords.end());
    for(c=commonwords.begin(); c!=commonwords.end(); c++) cout<<*c<<endl;
    cout<<commons<<" word(s) appear in all dictionaries"<<endl;
    return 0;
}