/*
Problem Description : Given the root of a binary tree, perform Inorder (Left, Root,
Right), Preorder (Root, Left, Right), and Postorder (Left, Right, Root) traversals and
print the node values.

for ex.
Tree :
      1
     / \
    2   3
   / \ / \
  4  5 6  7

Inorder   : 4 2 5 1 6 3 7
Preorder  : 1 2 4 5 3 6 7
Postorder : 4 5 2 6 7 3 1

Note : An empty tree (root == nullptr) prints nothing. Each traversal prints values
directly to standard output separated by spaces.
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

// 1. Left subtree
// 2. Root node
// 3. Right subtree
/*
Algorithm Used : Depth First Search (DFS) - Recursive Inorder Traversal
Intuition : Start from the root and, if it is not null, recursively traverse the left
subtree, print the current node's data, and then recursively traverse the right
subtree.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree.

Aux. Space Req. : O(H)
For recursion stack, where H is the height of the tree (O(log N) balanced, O(N) worst
case for a skewed tree).
*/
void traverseInorder(TreeNode *root)
{
    if (root != nullptr)
    {
        traverseInorder(root->left);
        cout << root->data << ' ';
        traverseInorder(root->right);
    }
}

// 1. Root node
// 2. Left subtree
// 3. Right subtree
/*
Algorithm Used : Depth First Search (DFS) - Recursive Preorder Traversal
Intuition : Start from the root and, if it is not null, print the current node's data
first, then recursively traverse the left subtree followed by the right subtree.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree.

Aux. Space Req. : O(H)
For recursion stack, where H is the height of the tree (O(log N) balanced, O(N) worst
case for a skewed tree).
*/
void traversePreorder(TreeNode *root)
{
    if (root != nullptr)
    {
        cout << root->data << ' ';
        traversePreorder(root->left);
        traversePreorder(root->right);
    }
}

// 1. Left subtree
// 2. Right subtree
// 3. Root node
/*
Algorithm Used : Depth First Search (DFS) - Recursive Postorder Traversal
Intuition : Start from the root and, if it is not null, recursively traverse the left
subtree, then the right subtree, and finally print the current node's data.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree.

Aux. Space Req. : O(H)
For recursion stack, where H is the height of the tree (O(log N) balanced, O(N) worst
case for a skewed tree).
*/
void traversePostorder(TreeNode *root)
{
    if (root != nullptr)
    {
        traversePostorder(root->left);
        traversePostorder(root->right);
        cout << root->data << ' ';
    }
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

    cout << "Inorder   : "; // 4 2 5 1 6 3 7
    traverseInorder(root);
    cout << endl;

    cout << "Preorder  : "; // 1 2 4 5 3 6 7
    traversePreorder(root);
    cout << endl;

    cout << "Postorder : "; // 4 5 2 6 7 3 1
    traversePostorder(root);
    cout << endl;

    return 0;
}