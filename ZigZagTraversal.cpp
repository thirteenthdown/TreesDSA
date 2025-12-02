#include <iostream>
#include <vector>
#include <queue>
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

// The user-provided Solution class
class Solution {
  public:
    // Function to store the zig zag order traversal of tree in a list.
    vector<int> zigZagTraversal(Node* root) {
        vector<int> result;
        if (root==nullptr){
            return result;
        }
        queue<Node*> q;
        q.push(root);

        bool leftToRight=true;

        while(!q.empty()){
            int size = q.size();
            vector<int> ans(size);

            for(int i=0; i<size; i++){
                Node* frontNode=q.front();
                q.pop();

                int index=leftToRight ? i : size-i-1;
                ans[index]=frontNode->data;

                if(frontNode->left){ q.push(frontNode->left); }
                if(frontNode->right){ q.push(frontNode->right); }

            }
            leftToRight=!leftToRight;
            for(auto i: ans){
                result.push_back(i);
            }
        }
        return result;
    }
};

// Main function to drive the code
int main() {
    // 1. Create a sample tree to test the traversal
    /*
            1
           / \
          2   3
         / \ / \
        4  5 6  7
    */
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->left = new Node(6);
    root->right->right = new Node(7);

    // 2. Create an instance of the Solution class
    Solution sol;

    // 3. Call the zigZagTraversal function
    vector<int> result = sol.zigZagTraversal(root);

    // 4. Print the result
    cout << "Zig Zag Traversal: ";
    for (int i = 0; i < result.size(); ++i) {
        cout << result[i] << " ";
    }
    cout << endl;

    return 0;
}