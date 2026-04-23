#include <iostream>
#include <map>
#include <utility>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>

using namespace std;

int main(){
    int N,K;
    double x,y;
    double d;
    double mind;
    int c=0;
    string poi;
    map<string,vector<pair<double,double>>> pois;
    vector<pair<double,double>> track;
    vector<string> points;

    cin>>N;
    for(int i=0; i<N; i++) {
        cin>>x>>y>>poi;
        if(pois[poi].empty()) points.push_back(poi);
        pois[poi].push_back(make_pair(x, y));
    }
    cin>>K;
    for(int i=0; i<K; i++){
        cin>>x>>y;
        track.push_back(make_pair(x,y));
    }
    sort(points.begin(),points.end());
    for(auto tr:track){
        cout<<int(tr.first)<<" "<<int(tr.second)<<endl;
        for(const auto& p:points){
            for(auto & i : pois[p]){
                d=sqrt(pow((int(i.first-tr.first)),2)+pow((int(i.second-tr.second)),2));
                if(c==0){
                    mind=d;
                    c++;
                }
                if(mind>d) mind=d;
            }
            cout<<"  "<<p<<" ";
            cout<<fixed<<setprecision(3)<<mind<<endl;
            c=0;
        }
    }
}