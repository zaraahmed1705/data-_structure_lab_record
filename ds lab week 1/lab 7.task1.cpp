#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = NULL;
    }
};

class BST {
public:
    Node* root;

    BST() {
        root = NULL;
    }

    // Insert Node in BST
    Node* insert(Node* root, int value) {

        if (root == NULL) {
            return new Node(value);
        }

        if (value < root->data) {
            root->left = insert(root->left, value);
        }
        else if (value > root->data) {
            root->right = insert(root->right, value);
        }

        return root;
    }

    // Pre Order (NRL)
    // Node -> Right -> Left
    void preOrder(Node* root) {

        if (root == NULL)
            return;

        cout << root->data << " ";
        preOrder(root->right);
        preOrder(root->left);
    }

    // Post Order (RLN)
    // Right -> Left -> Node
    void postOrder(Node* root) {

        if (root == NULL)
            return;

        postOrder(root->right);
        postOrder(root->left);
        cout << root->data << " ";
    }

    // In Order (RNL)
    // Right -> Node -> Left
    void inOrder(Node* root) {

        if (root == NULL)
            return;

        inOrder(root->right);
        cout << root->data << " ";
        inOrder(root->left);
    }
};

int main() {

    BST tree;

    // Insert values
    tree.root = tree.insert(tree.root, 50);
    tree.root = tree.insert(tree.root, 30);
    tree.root = tree.insert(tree.root, 70);
    tree.root = tree.insert(tree.root, 20);
    tree.root = tree.insert(tree.root, 40);
    tree.root = tree.insert(tree.root, 60);
    tree.root = tree.insert(tree.root, 80);

    cout << "Pre Order (NRL):" << endl;
    tree.preOrder(tree.root);

    cout << "\nPost Order (RLN):" << endl;
    tree.postOrder(tree.root);

    cout << "\nIn Order (RNL):" << endl;
    tree.inOrder(tree.root);

    return 0;
}
