/*
Problem Description : Given the root of a binary tree and two nodes p and q, find
their lowest (closest) common ancestor (LCA) in the tree. The LCA is the lowest node
that has both p and q as descendants.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7
        \
         8
p = 4, q = 8

2

Note : A node is allowed to be a descendant of itself (if p is an ancestor of q, p is
the LCA). Nodes are matched by pointer rather than value, and both p and q are assumed
to exist in the tree. If the tree is empty (root == nullptr), returns nullptr.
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
Intuition : Use recursive traversal on the left and right subtrees. If the current
node is nullptr, p, or q, return it directly to signal that p or q exists here. At
each node, if both left and right return non-null, both nodes exist below it, so the
current node is the closest/lowest common ancestor; otherwise return the non-null side.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited at most once).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for balanced
trees, O(N) worst case for skewed trees).

Note : Assumes both p and q exist in the tree; if only one of p or q exists in the
tree, this implementation returns that existing node instead of nullptr because it
short-circuits on root == p || root == q. Returns nullptr if root is nullptr.
*/
TreeNode *getLowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q)
{
    if (root == nullptr || root == p || root == q)
    {
        return root;
    }
    TreeNode *left = getLowestCommonAncestor(root->left, p, q);
    TreeNode *right = getLowestCommonAncestor(root->right, p, q);

    if (left == nullptr)
    {
        return right;
    }
    else if (right == nullptr)
    {
        return left;
    }
    else
    {
        return root;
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

    TreeNode *node1 = root->left->left;
    TreeNode *five = root->left->right;
    TreeNode *node2 = new TreeNode(8);
    five->right = node2;

    TreeNode *closestAncestor = getLowestCommonAncestor(root, node1, node2);

    cout << "The closest ancestor of " << node1->data << " and " << node2->data << " : "
         << closestAncestor->data;

    return 0;
}