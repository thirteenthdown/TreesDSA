#include <iostream>
#include <queue>

using namespace std;

class node {
public:
    int data;
    node* left;
    node* right;

    node(int d) {
        this->data = d;
        this->left = nullptr;  // Changed NULL to nullptr
        this->right = nullptr; // Changed NULL to nullptr
    }
};

node* buildTree(node* root) {
    cout << "Enter the data: " << endl;
    int data;
    cin >> data;

    if (data == -1) {
        return nullptr; // Changed NULL to nullptr
    }

    root = new node(data);

    cout << "Enter data for inserting in the left of " << data << endl;
    root->left = buildTree(root->left);
    cout << "Enter data for inserting in the right of " << data << endl;
    root->right = buildTree(root->right);
    return root;
}

void levelOrderTraversal(node* root) {
    if (root == nullptr) { // Changed NULL to nullptr
        return;
    }

    queue<node*> q;
    q.push(root);
    q.push(nullptr); // Changed NULL to nullptr for the level separator

    while (!q.empty()) {
        node* temp = q.front();
        q.pop();

        if (temp == nullptr) { // Changed NULL to nullptr
            cout << endl;
            if (!q.empty()) {
                q.push(nullptr); // Changed NULL to nullptr
            }
        } else {
            cout << temp->data << " ";
            if (temp->left) {
                q.push(temp->left);
            }
            if (temp->right) {
                q.push(temp->right);
            }
        }
    }
}

int main() {
    node* root = nullptr; // Changed NULL to nullptr

    // Creating a binary tree
    root = buildTree(root);
    // 20 10 5 -1 -1 15 -1 -1 30 25 -1 -1 35 -1 -1.

    // Level Order Traversal
    cout << "printing the level order traversal output " << endl;
    levelOrderTraversal(root);

    return 0;
}