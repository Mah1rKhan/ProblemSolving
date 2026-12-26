/*
Problem Description : Given the root of a binary tree, find its maximum height
(depth), defined as the number of nodes along the longest path from the root node down
to a leaf node.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

3

Note : Height is measured in number of nodes (a single-node tree has height 1). If the
tree is empty (root == nullptr), returns 0.
*/
#include <iostream>
using namespace std;

class TreeNode
{
public:
    int data;
    TreeNode *left;
    TreeNode *right;

    TreeNode(int data, TreeNode *left = nullptr, TreeNode *right = nullptr)
    {
        this->data = data;
        this->left = left;
        this->right = right;
    }
};

/*
Algorithm Used : Recursive Depth First Search (Postorder DFS)
Intuition : The height of an empty tree is 0 and the height of a tree with 1 node
(root node) is 1. Recursively compute the height of the left and right subtrees using
the recurrence relation maxHeight = 1 + max(maxHeight(left), maxHeight(right)).

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited once).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for balanced
trees, O(N) worst case for skewed trees).

Note : Returns 0 if root is nullptr.
*/

int getMaxHeight(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    int leftHeight = getMaxHeight(root->left);
    int rightHeight = getMaxHeight(root->right);
    return 1 + max(leftHeight, rightHeight);
}

int main()
{
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);

    int maxHeight = getMaxHeight(root);
    cout << "Maximum height/depth of the tree : " << maxHeight;

    return 0;
}