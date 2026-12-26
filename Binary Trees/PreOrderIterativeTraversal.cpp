/*
Problem Description : Given the root of a binary tree, print its preorder traversal
(Root, Left, Right) iteratively without using recursion.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

1 2 4 5 3 6 7

Note : Prints the node values directly to stdout separated by spaces (without a trailing
newline). If the tree is empty (root == nullptr), nothing is printed.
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
Algorithm Used : Iterative Depth First Search (Explicit Stack)
Intuition : Use a stack starting with the root node. In each step, pop the top node,
print its value, and push its right child before its left child (so the left child sits
on top of the stack and is processed first in Root, Left, Right order).

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is pushed and popped once).

Aux. Space Req. : O(H)
For the explicit stack, where H is the height of the tree (O(log N) for balanced trees,
O(N) worst case for a left-skewed tree with right children).

Note : Prints directly to stdout without a trailing newline; returns early without
printing if root is nullptr.
*/

void traversePreOrder(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }

    stack<TreeNode *> st;
    st.push(root);

    while (!st.empty())
    {
        root = st.top();
        st.pop();

        cout << root->data << ' ';
        if (root->right)
        {
            st.push(root->right);
        }
        if (root->left)
        {
            st.push(root->left);
        }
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

    cout << "Preorder  : "; // 1 2 4 5 3 6 7
    traversePreOrder(root);
    cout << endl;

    return 0;
}