#include <iostream>
using namespace std;

struct Node {   // AVL tree
    int key;
    Node *left, *right;
    int height;
};

int height(Node *N) {
    if (N == nullptr) return 0;
    return N->height;
}

Node* newNode(int newkey) {
    Node* newNode = new Node;
    newNode->key = newkey;
    newNode->left = newNode->right = nullptr;
    newNode->height = 1;
    return(newNode);
}

Node *rightRotate(Node *y) {
    Node *x = y->left;
    Node *tmpNode = x->right;
    x->right = y;
    y->left = tmpNode;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

Node *leftRotate(Node *x) {
    Node *y = x->right;
    Node *tmpNode = y->left;
    y->left = x;
    x->right = tmpNode;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

int getBalance(Node *N) {
    if (N == nullptr) return 0;
    return height(N->left) - height(N->right);
}

Node* insert(Node* currNode, int key) {
    if (currNode == nullptr) // 1. εισαγωγή στο BST χωρίς ζύγισμα
        return(newNode(key));
    if (key < currNode->key)
        currNode->left = insert(currNode->left, key);
    else if (key > currNode->key)
        currNode->right = insert(currNode->right, key);
    else
        return currNode;

    currNode->height = 1 + max(height(currNode->left), height(currNode->right)); // 2. ενημέρωση υψών

    int balance = getBalance(currNode); // 3. έλεγχος ισορροπίας

    if (balance > 1 && key < currNode->left->key)  // Left Left
        return rightRotate(currNode);

    if (balance < -1 && key > currNode->right->key)  // Right Right
        return leftRotate(currNode);

    if (balance > 1 && key > currNode->left->key) {   // Left Right
        currNode->left = leftRotate(currNode->left);
        return rightRotate(currNode);
    }

    if (balance < -1 && key < currNode->right->key) { // Right Left
        currNode->right = rightRotate(currNode->right);
        return leftRotate(currNode);
    }
    return currNode;
}

Node * minValueNode(Node* subtree) {
    Node* current = subtree;
    while (current->left != nullptr)
        current = current->left;
    return current;
}

Node* deleteNode(Node* root, int keyToDelete) {
    if (root == nullptr) // 1: STANDARD BST DELETE
        return root;

    if (keyToDelete < root->key )
        root->left = deleteNode(root->left, keyToDelete);
    else if(keyToDelete > root->key )
        root->right = deleteNode(root->right, keyToDelete);
    else {
        if( (root->left == nullptr) || (root->right == nullptr) )  { //1 ή 0 παιδιά
            Node *temp = root->left ?
                         root->left :
                         root->right;

            if (temp == nullptr) { //Κανένα παιδί
                temp = root;
                root = nullptr;
            }
            else // 1 παιδί
                *root = *temp;
            free(temp);
        }
        else {
            Node* temp = minValueNode(root->right); // 2 παιδιά: Βρες τον διάδοχο (μικρότερη τιμή στο δεξί υ/δ)
            root->key = temp->key;
            root->right = deleteNode(root->right,temp->key); // διαγραφή διαδόχου
        }
    }

    if (root == nullptr)
        return root;

    root->height = 1 + max(height(root->left), height(root->right)); // 2: ενημέρωση του ύψους

    int balance = getBalance(root); // 3: έλεγχος ισορροπίας

    if (balance > 1 && getBalance(root->left) >= 0) // Left Left
        return rightRotate(root);

    if (balance > 1 && getBalance(root->left) < 0) { // Left Right
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0) // Right Right
        return leftRotate(root);

    if (balance < -1 && getBalance(root->right) > 0) { // Right Left
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}


void preOrder(Node *root) {
    if (root != nullptr) {
        cout << root->key << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

int main() {
    Node *root = nullptr;
    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    root = insert(root, 10);
    root = insert(root, 50);
    root = insert(root, 25);
    cout << "Preorder traversal of the new AVL tree:\n";
    preOrder(root);
    return 0;
}
