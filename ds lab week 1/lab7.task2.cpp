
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

    // Insert Node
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

    // Print Leaf Nodes
    void printLeafNodes(Node* root) {

        if (root == NULL)
            return;

        // Check Leaf Node
        if (root->left == NULL &&
            root->right == NULL) {

            cout << root->data << " ";
            return;
        }

        printLeafNodes(root->left);
        printLeafNodes(root->right);
    }

    // Count Leaf Nodes
    int countLeafNodes(Node* root) {

        if (root == NULL)
            return 0;

        // If node is a leaf
        if (root->left == NULL &&
            root->right == NULL) {

            return 1;
        }

        return countLeafNodes(root->left)
             + countLeafNodes(root->right);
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

    // Print Leaf Nodes
    cout << "Leaf Nodes are:" << endl;
    tree.printLeafNodes(tree.root);

    // Count Leaf Nodes
    cout << "\nTotal Leaf Nodes:" << endl;
    cout << tree.countLeafNodes(tree.root);

    return 0;
}
