/*
Problem Description : Given the root of a binary tree, print its inorder traversal
(Left, Root, Right) iteratively without using recursion.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

4 2 5 1 6 3 7

Note : Prints the node values directly to stdout separated by spaces. If the tree is
empty (root == nullptr), nothing is printed.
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
Intuition : Simulate the recursive call stack using a manually created stack: keep
pushing nodes while moving left, then pop and print the top node and move to its
right child.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is pushed and popped
once).

Aux. Space Req. : O(H)
For the explicit stack, where H is the height of the tree (O(log N) for balanced
trees, O(N) worst case for a left-skewed tree).

Note : Prints directly to stdout rather than returning a list; returns early without
printing if root is nullptr.
*/

void traverseInOrder(TreeNode *root)
{
    // Left , Root, Right
    if (root == nullptr)
    {
        return;
    }
    stack<TreeNode *> st;

    TreeNode *node = root;

    while (true)
    {
        if (node != nullptr)
        {
            st.push(node);
            node = node->left;
        }
        else
        {
            if (st.empty())
            {
                break;
            }
            node = st.top();
            st.pop();
            cout << node->data << ' ';
            node = node->right;
        }
    }
    cout << endl;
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

    cout << "Inorder  : "; // 4 2 5 1 6 3 7
    traverseInOrder(root);
    cout << endl;

    return 0;
}