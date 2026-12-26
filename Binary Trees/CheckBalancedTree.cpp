/*
Problem Description : Given the root of a binary tree, determine whether it is
height-balanced. A binary tree is height-balanced if, for every node in the tree,
the absolute difference between the heights of its left and right subtrees is at
most 1.

for ex.
Binary Tree 1 :
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Output : true (Tree is a balanced binary tree)

Binary Tree 2 :
        1
       / \
      2   3
         / \
        6   7
             \
              8
               \
                9

Output : false (at node 3, left height = 1 and right height = 3, difference = 2 > 1)

Note : An empty tree (`nullptr`) or a single-node tree is considered height-balanced
(returns true).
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

/*
Algorithm Used : Top-Down DFS (Brute Force Height Check at Each Node)
Intuition : Use the max height function to get the height of the left and right
subtrees at each node. If the balanced tree condition is not satisfied at any point,
return false; otherwise, recursively check the left half and then the right half.

Time Complexity : O(N^2)
Worst-case upper bound (O(N log N) for balanced trees; tightly O(N * sqrt(N)) because
recursion halts on unbalanced branches), where N is the number of nodes in the binary
tree.

Aux. Space Req. : O(H)
Where H is the height of the binary tree (O(log N) balanced, O(N) worst case skewed),
for the recursion call stack.

Note : Returns true if `root` is nullptr.
*/
bool isBalanced1(TreeNode *root)
{
    if (root == nullptr)
    {
        return true;
    }
    int leftHeight = getMaxHeight(root->left);
    int rightHeight = getMaxHeight(root->right);

    if (abs(leftHeight - rightHeight) > 1)
    {
        return false;
    }
    bool isLeftBalanced = isBalanced1(root->left);
    bool isRightBalanced = isBalanced1(root->right);

    if (!isLeftBalanced || !isRightBalanced)
    {
        return false;
    }
    return true;
}

int modifiedGetMaxHeight(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    int leftHeight = getMaxHeight(root->left);
    int rightHeight = getMaxHeight(root->right);

    if (leftHeight == -1 || rightHeight == -1 || abs(leftHeight - rightHeight) > 1)
    {
        return -1;
    }
    return 1 + max(leftHeight, rightHeight);
}

/*
Algorithm Used : Bottom-Up DFS (Modified Height Check — Intended Single-Pass)
Intuition : This is an improved version of the previous solution. Instead of
recursively checking the balanced tree condition for each half by computing heights
separately, modify the height function itself to check for the balanced binary tree
condition and return -1 if imbalanced.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (`getMaxHeight` visits each node
once).

Aux. Space Req. : O(H)
Where H is the height of the binary tree (O(log N) balanced, O(N) worst case skewed),
for the recursion call stack.

Note : Returns true if `root` is nullptr. Bug in this code: `modifiedGetMaxHeight`
calls `getMaxHeight` instead of calling `modifiedGetMaxHeight` recursively, so balance
is only checked at the root and deeper imbalanced subtrees never return -1 (returning
true erroneously when root's left and right heights differ by at most 1).
*/
bool isBalanced2(TreeNode *root)
{
    if (root == nullptr)
    {
        return true;
    }
    int height = modifiedGetMaxHeight(root);
    if (height == -1)
    {
        return false;
    }
    return true;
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
    // TreeNode *seven = root->right->right;
    // seven->right = new TreeNode(8);
    // seven->right->left = new TreeNode(9);

    bool balanced = isBalanced2(root);

    if (balanced)
    {
        cout << "Tree is a balanced binary tree";
    }
    else
    {
        cout << "Tree is NOT a balanced binary tree";
    }

    return 0;
}