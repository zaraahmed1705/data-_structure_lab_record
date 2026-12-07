
#include <iostream>
#include <queue>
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

    // Right Rotation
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

    // Left Rotation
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

    // Insert Node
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

        // Balance Factor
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

    // Level Order Traversal
    void levelOrder(Node* root) {

        if (root == NULL)
            return;

        queue<Node*> q;

        q.push(root);

        while (!q.empty()) {

            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != NULL)
                q.push(current->left);

            if (current->right != NULL)
                q.push(current->right);
        }
    }
};

int main() {

    AVL tree;
    Node* root = NULL;

    // Insert values in AVL Tree
    root = tree.insert(root, 30);
    root = tree.insert(root, 20);
    root = tree.insert(root, 40);
    root = tree.insert(root, 10);
    root = tree.insert(root, 25);
    root = tree.insert(root, 35);
    root = tree.insert(root, 50);

    // Level Order Traversal
    cout << "Level Order Traversal of AVL Tree:"
         << endl;

    tree.levelOrder(root);

    return 0;
}
