#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

bool desc(const int &i, const int &j){
    return i>j;
}

bool asc(const int &i, const int &j){
    return i<j;
}

int main(){
    vector<int> v= {10, 9 ,8, 7, 6, 4, 3, 2, 1};
    nth_element(v.begin(),v.begin()+1,v.end(), less{});
    cout<<"The 2nd smallest number is "<<v[1]<<endl;
    nth_element(v.begin(),v.begin()+1,v.end(), greater{});
    cout<<"The 2nd largest number is "<<v[1]<<endl;
    nth_element(v.begin(),v.begin()+3,v.end(), desc);
    cout<<"The 4th largest number is "<<v[3]<<endl;
    nth_element(v.begin(),v.begin()+3,v.end(), asc);
    cout<<"The 4th smallest number is "<<v[3]<<endl;
}