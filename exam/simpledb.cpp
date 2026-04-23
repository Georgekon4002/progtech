#include <iostream>
#include <tuple>
#include <vector>
#include <algorithm>
using namespace std;

typedef tuple<int,string,string,int,int> datum;

bool asc_id(const datum &t1, const datum &t2){
    return get<0>(t1)<get<0>(t2);
}

bool desc_id(const datum &t1, const datum &t2){
    return get<0>(t1)>get<0>(t2);
}

bool asc_name(const datum &t1, const datum &t2){
    if(get<2>(t1)==get<2>(t2)) return get<1>(t1)<get<1>(t2);
    return get<2>(t1)<get<2>(t2);
}

bool desc_name(const datum &t1, const datum &t2){
    if(get<2>(t1)==get<2>(t2)) return get<1>(t1)>get<1>(t2);
    if(get<2>(t1)==get<2>(t2) && get<1>(t1)==get<1>(t2)) return get<0>(t1)<get<0>(t2);
    return get<2>(t1)>get<2>(t2);
}

bool asc_year(const datum &t1, const datum &t2){
    if(get<3>(t1)==get<3>(t2)) return get<0>(t1)<get<0>(t2);
    return get<3>(t1)<get<3>(t2);
}

bool desc_year(const datum &t1, const datum &t2){
    if(get<3>(t1)==get<3>(t2)) return get<0>(t1)<get<0>(t2);
    return get<3>(t1)>get<3>(t2);
}

bool asc_salary(const datum &t1, const datum &t2){
    if(get<4>(t1)==get<4>(t2)) return get<0>(t1)<get<0>(t2);
    return get<4>(t1)<get<4>(t2);
}

bool desc_salary(const datum &t1, const datum &t2){
    if(get<4>(t1)==get<4>(t2)) return get<0>(t1)<get<0>(t2);
    return get<4>(t1)>get<4>(t2);
}

int main(){
    int N,M;
    int id,year,salary;
    string name,surname;
    string what,order;
    int item;
    vector<tuple<int,string,string,int,int>> data;
    vector<tuple<string,string,int>> queries;
    cin>>N;
    for(int i=0; i<N; i++){
        cin>>id>>name>>surname>>year>>salary;
        data.push_back(make_tuple(id,name,surname,year,salary));
    }
    cin>>M;
    for(int i=0; i<M; i++){
        cin>>what>>order>>item;
        queries.push_back(make_tuple(what,order,item));
    }
    for(auto it:queries){
        if(get<0>(it)=="id"){
            if(get<1>(it)=="asc"){
                partial_sort(data.begin(), data.begin()+get<2>(it), data.end(), asc_id);
            }
            else{
                partial_sort(data.begin(), data.begin()+get<2>(it), data.end(), desc_id);
            }
        }
        else if(get<0>(it)=="name"){
            if(get<1>(it)=="asc"){
                partial_sort(data.begin(), data.begin()+get<2>(it), data.end(), asc_name);
            }
            else{
                partial_sort(data.begin(), data.begin()+get<2>(it), data.end(), desc_name);
            }
        }
        else if(get<0>(it)=="year"){
            if(get<1>(it)=="asc"){
                partial_sort(data.begin(), data.begin()+get<2>(it), data.end(), asc_year);
            }
            else{
                partial_sort(data.begin(), data.begin()+get<2>(it), data.end(), desc_year);
            }
        }
        else if(get<0>(it)=="salary"){
            if(get<1>(it)=="asc"){
                partial_sort(data.begin(), data.begin()+get<2>(it), data.end(), asc_salary);
            }
            else{
                partial_sort(data.begin(), data.begin()+get<2>(it), data.end(), desc_salary);
            }
        }
        cout<<"Query: "<<get<0>(it)<<" "<<get<1>(it)<<" "<<get<2>(it)<<endl;
        vector<datum>::iterator ve=data.begin();
        for(int i=0; i<get<2>(it); i++){
            cout<<get<0>(*ve)<<" "<<get<1>(*ve)<<" "<<get<2>(*ve)<<" "<<get<3>(*ve)<<" "<<get<4>(*ve)<<endl;
            ve++;
        }
    }
}
