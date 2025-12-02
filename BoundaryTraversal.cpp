#include <iostream>
#include <vector>
#include <algorithm>

// Standard using declaration
using namespace std;

// Definition for a binary tree node, required by the Solution class
struct Node {
    int data;
    Node *left;
    Node *right;

    // Constructor for easy node creation
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

// The corrected Solution class
class Solution {
public:
    void traverseLeft(Node* root, vector<int> &ans) {
        // Base case: Stop if the node is null or a leaf node.
        if (root == nullptr || (root->left == nullptr && root->right == nullptr)) {
            return;
        }
        
        // Add node data before recursive call for top-down order
        ans.push_back(root->data);
        
        if (root->left) {
            traverseLeft(root->left, ans);
        } else {
            traverseLeft(root->right, ans);
        }
    }

    void traverseLeaf(Node* root, vector<int> &ans) {
        // Base case
        if (root == nullptr) {
            return;
        }
        // If it's a leaf node, add it to the result.
        if (root->left == nullptr && root->right == nullptr) {
            ans.push_back(root->data);
            return;
        }
        traverseLeaf(root->left, ans);
        traverseLeaf(root->right, ans);
    }

    void traverseRight(Node* root, vector<int> &ans) {
        // Base case: Stop if the node is null or a leaf node.
        if (root == nullptr || (root->left == nullptr && root->right == nullptr)) {
            return;
        }
        
        if (root->right) {
            traverseRight(root->right, ans);
        } else {
            traverseRight(root->left, ans);
        }
        
        // Add node data after the recursive call for bottom-up (reverse) order.
        ans.push_back(root->data);
    }

    vector<int> boundaryTraversal(Node *root) {
        vector<int> ans;
        if (root == nullptr) {
            return ans;
        }

        ans.push_back(root->data);
        
        // 1. Traverse the left boundary (excluding leaves)
        traverseLeft(root->left, ans);
        
        // 2. Traverse all leaf nodes
        traverseLeaf(root->left, ans);
        traverseLeaf(root->right, ans);
        
        // 3. Traverse the right boundary in reverse (excluding leaves)
        traverseRight(root->right, ans);
        
        return ans;
    }
};

// Main function to drive the code
int main() {
    // 1. Create a sample tree
    /*
            20
           /  \
          8    22
         / \    \
        4  12    25
           / \
          10  14
    */
    Node* root = new Node(20);
    root->left = new Node(8);
    root->left->left = new Node(4);
    root->left->right = new Node(12);
    root->left->right->left = new Node(10);
    root->left->right->right = new Node(14);
    root->right = new Node(22);
    root->right->right = new Node(25);

    // 2. Create an instance of the Solution class
    Solution sol;

    // 3. Call the boundaryTraversal function
    vector<int> result = sol.boundaryTraversal(root);

    // 4. Print the result
    cout << "Boundary Traversal: ";
    for (int val : result) {
        cout << val << " ";
    }
    cout << endl;

    return 0;
}