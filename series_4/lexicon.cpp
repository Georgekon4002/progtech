#include <iostream>
using namespace std;

class lexicon{
private:
    struct node{
        string key;
        node *left, *right;
        int f=1;
        node(const string &s): key(s), left(nullptr), right(nullptr), f(1) {};
    };
    node *root;

    static node* insert_node(node *p, const string &s){
        node* temp=new node(s);
        if(p==nullptr) return temp;
        else if(s>p->key){
            p->right=insert_node(p->right,s);
        }
        else if(s<p->key){
            p->left=insert_node(p->left,s);
        }
        else if(s==p->key) p->f++;
        return p;
    }

    static node* search_node(node *p, const string &s){
        if(p==nullptr) return nullptr;
        if(s>p->key) return search_node(p->right,s);
        else if(s<p->key) return search_node(p->left,s);
        else if(s==p->key) return p;
        return nullptr;
    }

    static node* delete_node(node *p, const string &s) {
        if (p == nullptr) return p;
        if (s < p->key) p->left = delete_node(p->left, s);
        else if (s > p->key) p->right = delete_node(p->right, s);
        else {
            if (p->left == nullptr) {
                node *temp = p->right;
                free(p);
                return temp;
            }
            if (p->right == nullptr) {
                node *temp = p->left;
                free(p);
                return temp;
            }
            node* temp=p->left;
            while(temp->left!=nullptr) temp=temp->left;
            p->key=temp->key;
            p->f=temp->f;
            p->left=delete_node(p->left,temp->key);
        }
        return p;
    }

    void delete_lexicon(node *p){
        if(p==nullptr) return;
        delete_lexicon(p->left);
        delete_lexicon(p->right);
        delete p;
    }

public:
    lexicon(): root(nullptr) {};
    ~lexicon() {delete_lexicon(root);}
    void insert(const string &s){root=insert_node(root, s);}

    int lookup(const string &s) const{
        node *n=search_node(root,s);
        if(n==nullptr) return 0;
        else return n->f;
    }

    int depth(const string &s){
        if(lookup(s)==0) return -1;
        int d=0;
        node* temp=root;
        while(true){
            if (s > temp->key) {temp = temp->right; d++; continue;}
            else if (s < temp->key) {temp = temp->left; d++; continue;}
            else if (s == temp->key) return d;
        }
    }

    void replace(const string &s1, const string &s2){
        if(lookup(s1)==0) return;
        node *n1=search_node(root,s1);
        int newf=n1->f;
        root=delete_node(root, s1);
        if(lookup(s2)==0){
            insert(s2);
            node *n2=search_node(root,s2);
            n2->f=newf;
        }
        else{
            node *n2=search_node(root,s2);
            n2->f+=newf;
        }
    }

    void inorder(node* p) const{
        if(p==nullptr) return;
        inorder(p->left);
        cout<<p->key<<" "<<p->f<<endl;
        inorder(p->right);
    }

    friend ostream & operator << (ostream &out, const lexicon &l){
        l.inorder(l.root);
        out<<"";
        return out;
    }
};