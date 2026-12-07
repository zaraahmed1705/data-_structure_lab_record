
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

    // Inorder Traversal
    void inorder(Node* root) {

        if (root == NULL)
            return;

        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }

    // Find Minimum Node
    Node* findMin(Node* root) {

        while (root->left != NULL) {
            root = root->left;
        }

        return root;
    }

    // Delete Node
    Node* deleteNode(Node* root, int value) {

        if (root == NULL)
            return NULL;

        if (value < root->data) {
            root->left = deleteNode(root->left, value);
        }

        else if (value > root->data) {
            root->right = deleteNode(root->right, value);
        }

        else {

            // Case 1: Node has no child
            if (root->left == NULL &&
                root->right == NULL) {

                delete root;
                return NULL;
            }

            // Case 2: Node has only right child
            else if (root->left == NULL) {

                Node* temp = root->right;
                delete root;
                return temp;
            }

            // Case 2: Node has only left child
            else if (root->right == NULL) {

                Node* temp = root->left;
                delete root;
                return temp;
            }

            // Case 3: Node has two children
            else {

                Node* temp = findMin(root->right);

                root->data = temp->data;

                root->right =
                    deleteNode(root->right, temp->data);
            }
        }

        return root;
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

    // Display Before Deletion
    cout << "BST Before Deletion:" << endl;
    tree.inorder(tree.root);

    // Delete Node 70
    tree.root = tree.deleteNode(tree.root, 70);

    // Display After Deletion
    cout << "\nBST After Deletion:" << endl;
    tree.inorder(tree.root);

    return 0;
}
