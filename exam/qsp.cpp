#include <iostream>
#include <stack>
#include <queue>
#include <string>
using namespace std;

int main(){
    int N;
    int n;
    int c=1;
    string operations;
    queue<int> q;
    stack<int> s;
    cin>>N;
    for(int i=0; i<N; i++){
        cin>>n;
        q.push(n);
    }
    cin>>operations;
    string::iterator str;
    for(str=operations.begin(); str!=operations.end(); str++){
        if(*str=='Q'){
            if(!q.empty()){
                int moveq=q.front();
                s.push(moveq);
                q.pop();
            }
            else{
                cout<<"error"<<endl;
                return 0;
            }
        }
        else if(*str=='S'){
            if(!s.empty()){
                int moves=s.top();
                q.push(moves);
                s.pop();
            }
            else{
                cout<<"error"<<endl;
                return 0;
            }
        }
        else if(*str=='P'){
            if(!q.empty()){
                queue<int> copy=q;
                while(!copy.empty()){
                    if(c==q.size()){
                        cout<<copy.front();
                        c=1;
                        break;
                    }
                    cout<<copy.front()<<" ";
                    copy.pop();
                    c++;
                }
                cout<<endl;
            }
            else{
                cout<<"error"<<endl;
                return 0;
            }
        }
    }
}