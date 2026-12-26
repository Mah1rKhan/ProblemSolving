/*
Problem Description : Given the root of a complete binary tree, count and return the
total number of nodes in the tree.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

7

Note : A complete binary tree has every level completely filled except possibly the
last, and all nodes in the last level are as far left as possible. Returns 0 if the
tree is empty (root == nullptr).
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
Algorithm Used : Recursive Depth First Search (Preorder Traversal)
Intuition : Traverse recursively in preorder (or any order) and return +1 for every
node traversed to get the total number of nodes.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree.

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for a
complete binary tree, O(N) worst case for an arbitrary skewed tree).

Note : Works on any binary tree (does not require completeness); returns 0 if root
is nullptr.
*/
int countNodes1(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    return 1 + countNodes1(root->left) + countNodes1(root->right);
}

int leftHeight(TreeNode *node)
{
    int h = 0;
    while (node)
    {
        h++;
        node = node->left;
    }
    return h;
}

int rightHeight(TreeNode *node)
{
    int h = 0;
    while (node)
    {
        h++;
        node = node->right;
    }
    return h;
}

/*
Algorithm Used : Optimal Divide and Conquer using Subtree Heights
Intuition : Traverse recursively to count nodes without counting all nodes, using the
fact that a full complete binary tree has 2^height - 1 nodes. Taking advantage of a
complete binary tree having all levels full or the last level left-concentrated, at
some point a full subtree is present (where left height equals right height) and we
return (1 << lh) - 1 and backtrack.

Time Complexity : O((log N)^2)
Where N is the number of nodes in the complete binary tree (at most O(log N)
recursive steps down one branch, each computing left and right heights in O(log N)
time).

Aux. Space Req. : O(log N)
For the recursion call stack (the height of a complete binary tree with N nodes).

Note : Requires the input tree to be a valid complete binary tree (gives incorrect
results on arbitrary incomplete trees). Uses (1 << lh) - 1, which assumes lh < 31
for 32-bit signed int; returns 0 if root is nullptr.
*/

int countNodes2(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    int lh = leftHeight(root);
    int rh = rightHeight(root);

    if (lh == rh)
    {
        return (1 << lh) - 1;
    }
    return 1 + countNodes2(root->left) + countNodes2(root->right);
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

    int nodes = countNodes2(root);

    cout << "Number of nodes in complete binary tree : " << nodes;

    return 0;
}
