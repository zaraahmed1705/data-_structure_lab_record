
#include <iostream>
#include <algorithm>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;
    int height;

    Node(int value) {
        data = value;
        left = right = NULL;
        height = 1;
    }
};

class AVL {
public:

    // Get Height
    int getHeight(Node* root) {
        if (root == NULL)
            return 0;

        return root->height;
    }

    // Get Balance Factor
    int getBalance(Node* root) {
        if (root == NULL)
            return 0;

        return getHeight(root->left) -
               getHeight(root->right);
    }

    // Right Rotation (LL Case)
    Node* rightRotate(Node* y) {

        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));

        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));

        return x;
    }

    // Left Rotation (RR Case)
    Node* leftRotate(Node* x) {

        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));

        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));

        return y;
    }

    // Insert Node in AVL Tree
    Node* insert(Node* root, int value) {

        if (root == NULL)
            return new Node(value);

        if (value < root->data)
            root->left = insert(root->left, value);

        else if (value > root->data)
            root->right = insert(root->right, value);

        else
            return root;

        // Update Height
        root->height = 1 + max(getHeight(root->left),
                               getHeight(root->right));

        // Get Balance Factor
        int balance = getBalance(root);

        // LL Case
        if (balance > 1 && value < root->left->data)
            return rightRotate(root);

        // RR Case
        if (balance < -1 && value > root->right->data)
            return leftRotate(root);

        // LR Case
        if (balance > 1 && value > root->left->data) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        // RL Case
        if (balance < -1 && value < root->right->data) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    // Inorder Traversal
    void inorder(Node* root) {

        if (root == NULL)
            return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
};

int main() {

    AVL tree;
    Node* root = NULL;

    // LL Rotation
    root = tree.insert(root, 30);
    root = tree.insert(root, 20);
    root = tree.insert(root, 10);

    cout << "LL Rotation (Right Rotation):" << endl;
    tree.inorder(root);
    cout << endl;

    // RR Rotation
    root = NULL;
    root = tree.insert(root, 10);
    root = tree.insert(root, 20);
    root = tree.insert(root, 30);

    cout << "\nRR Rotation (Left Rotation):" << endl;
    tree.inorder(root);
    cout << endl;

    // LR Rotation
    root = NULL;
    root = tree.insert(root, 30);
    root = tree.insert(root, 10);
    root = tree.insert(root, 20);

    cout << "\nLR Rotation:" << endl;
    tree.inorder(root);
    cout << endl;

    // RL Rotation
    root = NULL;
    root = tree.insert(root, 10);
    root = tree.insert(root, 30);
    root = tree.insert(root, 20);

    cout << "\nRL Rotation:" << endl;
    tree.inorder(root);
    cout << endl;

    return 0;
}
