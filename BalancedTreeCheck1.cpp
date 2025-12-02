#include <iostream>
#include <algorithm> // Required for std::max
#include <cmath>     // Required for std::abs

using namespace std;

// Definition for a binary tree node.
struct Node {
    int data;
    Node *left;
    Node *right;

    // Constructor to create a new node
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

// The user-provided Solution class (with a minor syntax fix)
class Solution {
  private:
    int height(struct Node* root){
        if (root==nullptr) return -1;
        int left=height(root->left);
        int right=height(root->right);
        int ans=max(left, right) + 1;
        return ans;
    }
  public:
    bool isBalanced(Node* root) {
        
        if (root==nullptr){
            return true;
        }
        bool left=isBalanced(root->left);
        bool right=isBalanced(root->right);
        
        bool diff=abs(height(root->left)-height(root->right))<=1;
        
        if(left&&right&&diff) {
            return true;
        }
        else{ return false;} // Fixed syntax error here
        
    }
};

// Driver code
int main() {
    Solution solution;

    // --- Test Case 1: A Balanced Tree ---
    /*
            1
           / \
          2   3
         / \
        4   5
    */
    Node* balancedRoot = new Node(1);
    balancedRoot->left = new Node(2);
    balancedRoot->right = new Node(3);
    balancedRoot->left->left = new Node(4);
    balancedRoot->left->right = new Node(5);

    cout << "Checking if the first tree is balanced..." << endl;
    if (solution.isBalanced(balancedRoot)) {
        cout << "Result: The tree is balanced." << endl;
    } else {
        cout << "Result: The tree is not balanced." << endl;
    }

    cout << "\n-----------------------------------\n\n";

    // --- Test Case 2: An Unbalanced Tree ---
    /*
            1
           /
          2
         /
        3
    */
    Node* unbalancedRoot = new Node(1);
    unbalancedRoot->left = new Node(2);
    unbalancedRoot->left->left = new Node(3);

    cout << "Checking if the second tree is balanced..." << endl;
    if (solution.isBalanced(unbalancedRoot)) {
        cout << "Result: The tree is balanced." << endl;
    } else {
        cout << "Result: The tree is not balanced." << endl;
    }

    return 0;
}