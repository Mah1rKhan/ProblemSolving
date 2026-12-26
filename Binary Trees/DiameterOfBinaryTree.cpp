/*
Problem Description : Given the root of a binary tree, find and return its diameter,
defined as the length (number of edges) of the longest path between any two nodes
in the tree. The path may or may not pass through the root.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7
          \  \
           9  0
            \
            10

6 (longest path is 4 -> 2 -> 1 -> 3 -> 6 -> 9 -> 10, which has 6 edges)

Note : Diameter is measured in number of edges (not nodes). Returns 0 if the tree is
empty (root == nullptr) or has only a single node.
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

// This is a helper function for getTreeDiameter1
void getTreeDiameter(TreeNode *root, int &diameter)
{
    if (root == nullptr)
    {
        return;
    }
    int leftHeight = getMaxHeight(root->left);
    int rightHeight = getMaxHeight(root->right);

    diameter = max(diameter, leftHeight + rightHeight);

    getTreeDiameter(root->left, diameter);
    getTreeDiameter(root->right, diameter);
}

/*
Algorithm Used : Brute Force Recursive DFS (Recomputing Subtree Heights at Every Node)
Intuition : The diameter at a node is max. left height + max. right height.
Recursively find diameter for the left and right subtrees, and at every step keep
checking for the maximum diameter.

Time Complexity : O(N^2)
In the worst case for skewed trees (O(N log N) for balanced trees), where N is the
number of nodes.

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for
balanced trees, O(N) worst case for skewed trees).

Note : Computes diameter in number of edges; returns 0 if root is nullptr or
single-node.
*/
int getTreeDiameter1(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    int diameter = 0;
    getTreeDiameter(root, diameter);
    return diameter;
}

int getMaxHeight(TreeNode *root, int &diameter)
{
    if (root == nullptr)
    {
        return 0;
    }
    int leftHeight = getMaxHeight(root->left, diameter);
    int rightHeight = getMaxHeight(root->right, diameter);
    diameter = max(diameter, leftHeight + rightHeight);
    return 1 + max(leftHeight, rightHeight);
}

/*
Algorithm Used : Single-Pass Postorder DFS (Height and Diameter Together)
Intuition : The diameter at any node is max. left height + max. right height. Modify
the max height function (using 1 + max(leftHeight, rightHeight)) to update and track
the maximum diameter recursively in a single pass.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited once).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for
balanced trees, O(N) worst case for skewed trees).

Note : Computes diameter in number of edges; returns 0 if root is nullptr or
single-node.
*/
int getTreeDiameter2(TreeNode *root)
{
    int diameter = 0;
    getMaxHeight(root, diameter);
    return diameter;
}

int main()
{
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->left = new TreeNode(6);
    TreeNode *six = root->right->left;
    root->right->right = new TreeNode(7);
    TreeNode *seven = root->right->right;
    seven->right = new TreeNode(0);

    six->right = new TreeNode(9);
    six->right->right = new TreeNode(10);

    int diameter = getTreeDiameter2(root);

    cout << "The Diameter of the tree is : " << diameter;

    return 0;
}