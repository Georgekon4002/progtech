#include <iostream>
#include <cstdio>

using namespace std;

struct node{
    int info;
    node *next;
};
typedef node *list;

node* input(){
    node *head=nullptr, *n;
    int data;
    while(scanf("%d", &data)==1){
        n=new node;
        n->info=data;
        n->next=head;
        head=n;
    }
    return head;
}

void print(node *p){
    while(p!=nullptr){
        cout<<p->info<<" ";
        p=p->next;
    }
    cout<<endl;
}

int max_find(node *p){
    int maximum;
    if(p!=nullptr){maximum=p->info;}
    else return 0;
    while(p!=nullptr){
        if(p->info>maximum){
            maximum=p->info;
        }
        p=p->next;
    }
    return maximum;
}

void max(node *p){
    int maximum=max_find(p);
    cout<<maximum<<endl;
}

void delmax(node *p){
    int maximum=max_find(p);
    if(maximum==0) return;
    if(p->info==maximum){
        node *temp=p;
        p=p->next;
        delete temp;
    }
    while(p!=nullptr && p->next!=nullptr){
        if(((p->next)->info)==maximum){
            node *q=p->next;
            p->next=q->next;
            delete q;
        }
    }
}

void concat(list &l1, list l2){
    node *p;
    if(l2==nullptr) return;
    if(l1==nullptr) l1=l2;
    else{
        p=l1;
        while(p->next!=nullptr) p=p->next;
        p->next=l2;
    }
}

node* odd_concat(list &l1, list l2){
    node *p;
    node *new_head=l1;
    int count=0;
    if(l2==nullptr) return nullptr;
    if(l1==nullptr){
        p=l2;
        new_head=l2;
        //ODDS CHECK IN L2
        while(p->next!=nullptr){
            if(p->info%2==0){
                if(count==0){
                    node *temp=p;
                    p=p->next;
                    new_head=p;
                    delete temp;
                }
                else{
                    node *temp=p;
                    p=p->next;
                    delete temp;
                }
            }
            else{
                if(count==0){
                    count++;
                    p=p->next;
                }
                else p=p->next;
            }
        }
        //ODDS CHECK LAST OBJECT OF L2
        if(p->info%2==0){
            if(count==0) return nullptr;
            else{
                node *temp=p;
                p=nullptr;
                delete temp;
            }
        }
        else{
            if(count==0){
                new_head=p;
                count++;
            }
            else p=nullptr;
        }
    }

    else{
        p=l1;
        //ODDS CHECK IN L1
        while(p->next!=nullptr){
            if(p->info%2==0){
                if(count==0){
                    node *temp=p;
                    p=p->next;
                    new_head=p;
                    delete temp;
                }
                else{
                    node *temp=p;
                    p=p->next;
                    delete temp;
                }
            }
            else{
                if(count==0){
                    count++;
                    new_head=p;
                    p=p->next;
                }
                else p=p->next;
            }
        }
        //ODDS CHECK LAST OBJECT OF L1
        if(p->info%2==0){
            if(count==0){
                node *temp=p;
                p=l2;
                new_head=l2;
                delete temp;
            }
            else{
                node *temp=p;
                p=l2;
                delete temp;
            }
        }
        else{
            if(count==0){
                p=l2;
                new_head=l2;
                count++;
            }
            else p=l2;
        }
        //ODDS CHECK IN L2
        while(p->next!=nullptr){
            if(p->info%2==0){
                if(count==0){
                    node *temp=p;
                    p=p->next;
                    new_head=p;
                    delete temp;
                }
                else{
                    node *temp=p;
                    p=p->next;
                    delete temp;
                }
            }
            else{
                if(count==0){
                    count++;
                    p=p->next;
                }
                else p=p->next;
            }
        }
        //ODDS CHECK LAST OBJECT OF L2
        if(p->info%2==0){
            if(count==0) return nullptr;
            else{
                node *temp=p;
                p=nullptr;
                delete temp;
            }
        }
        else{
            if(count==0){
                new_head=p;
                count++;
            }
            else p=nullptr;
        }
    }
    return new_head;
}

int main(){
    node *head;
    head=new node;
    cout<<"Input list: ";
    head=input();
    cout<<"The list is: ";
    print(head);
    cout<<"The maximum of the list is: ";
    max(head);
    delmax(head);
    cout<<"After delmax: ";
    print(head);
    node *head_A;
    head_A=new node;
    node *head_B;
    head_B=new node;
    cout<<"Input first list: ";
    head_A=input();
    cout<<"Input second list: ";
    head_B=input();
    cout<<"The first list  is: ";
    print(head_A);
    cout<<"The second list  is: ";
    print(head_B);
    concat(head_A, head_B);
    cout<<"These two lists concatenated: ";
    print(head_A);
    node *head_C;
    head_C=new node;
    node *head_D;
    head_D=new node;
    cout<<"Input first list: ";
    head_C=input();
    cout<<"Input second list: ";
    head_D=input();
    cout<<"The first list  is: ";
    print(head_C);
    cout<<"The second list  is: ";
    print(head_D);
    node *final_head;
    final_head=new node;
    final_head=odd_concat(head_C, head_D);
    cout<<"After odd_concat: ";
    print(final_head);
    return 0;
}