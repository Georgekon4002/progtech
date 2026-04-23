#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

bool absolute(const int &i, const int &j){
    return abs(i)<abs(j);
}

int main(){
    vector<int> v= {10, 9 ,8, 7, 6, 4, 3, -2, 1};
    vector<int>::iterator it;
    it=min_element(v.begin(),v.end(),absolute);
    cout<<*it<<endl;
    it=max_element(v.begin(),v.end());
    cout<<*it<<endl;
    it=min_element(v.begin(),v.end(),greater{});
    cout<<*it<<endl;
}