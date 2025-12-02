#include <iostream>
#include <utility> // Required for std::pair and std::make_pair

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

// The user-provided Solution class with corrected logic.
class Solution {
public:
    // Helper function that returns a pair: {is a SumTree, sum of the subtree}
    pair<bool, int> isSumTreeFast(Node* root) {
        // Base Case 1: An empty tree is a Sum Tree, and its sum is 0.
        if (root == nullptr) {
            return {true, 0}; // Modern C++ way to create a pair
        }
        
        // Base Case 2: A leaf node is also a Sum Tree. Its sum is its own data.
        if (root->left == nullptr && root->right == nullptr) {
            return {true, root->data};
        }
        
        // Recursively call for left and right subtrees.
        pair<bool, int> leftSubtree = isSumTreeFast(root->left);
        pair<bool, int> rightSubtree = isSumTreeFast(root->right);
        
        // Extract the information from the children's results.
        bool isLeftOK = leftSubtree.first;
        bool isRightOK = rightSubtree.first;
        
        // Check if the current node's data equals the sum of its subtrees.
        bool isCondnOK = root->data == leftSubtree.second + rightSubtree.second;
        
        pair<bool, int> ans;
        // Check if all three conditions are met.
        if (isLeftOK && isRightOK && isCondnOK) {
            ans.first = true;
            // The sum of the current tree is its own data + the sum of its subtrees.
            // This can also be written as '2 * root->data'.
            ans.second = root->data + leftSubtree.second + rightSubtree.second;
        } else {
            ans.first = false;
            // The sum value doesn't matter if it's not a Sum Tree, but we can return it anyway.
            ans.second = root->data + leftSubtree.second + rightSubtree.second;
        }
        return ans;
    }

    // Main public function to check if a tree is a Sum Tree.
    bool isSumTree(Node* root) {
        // Call the helper and return only the boolean result (the first element).
        return isSumTreeFast(root).first;
    }
};

// Driver code to test the solution.
int main() {
    Solution solution;

    // --- Test Case 1: A valid Sum Tree ---
    /*
            26
           /  \
          10   3
         / \    \
        4   6    3
    */
    Node* sumTreeRoot = new Node(26);
    sumTreeRoot->left = new Node(10);
    sumTreeRoot->right = new Node(3);
    sumTreeRoot->left->left = new Node(4);
    sumTreeRoot->left->right = new Node(6);
    sumTreeRoot->right->right = new Node(3);

    cout << "Checking if the first tree is a Sum Tree..." << endl;
    if (solution.isSumTree(sumTreeRoot)) {
        cout << "Result: Yes, it is a Sum Tree." << endl;
    } else {
        cout << "Result: No, it is not a Sum Tree." << endl;
    }

    cout << "\n-----------------------------------\n\n";

    // --- Test Case 2: An invalid Sum Tree ---
    /*
            10
           /  \
          20   30
         / \
        40  60
    */
    Node* notSumTreeRoot = new Node(10);
    notSumTreeRoot->left = new Node(20);
    notSumTreeRoot->right = new Node(30);
    notSumTreeRoot->left->left = new Node(40);
    notSumTreeRoot->left->right = new Node(60);

    cout << "Checking if the second tree is a Sum Tree..." << endl;
    if (solution.isSumTree(notSumTreeRoot)) {
        cout << "Result: Yes, it is a Sum Tree." << endl;
    } else {
        cout << "Result: No, it is not a Sum Tree." << endl;
    }

    return 0;
}