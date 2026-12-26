/*
Problem Description : Given the root of a Binary Search Tree (BST) and two nodes p and
q in the tree, find and return their Lowest Common Ancestor (LCA). The LCA of p and q
is the deepest node in the BST that has both p and q as descendants (a node can be a
descendant of itself).

for ex.
BST :
        10
       /  \
      5    15
     / \   / \
    2   8 12  18
   / \ / \
  1  3 6  9

p = 3, q = 6

Lowest Common Ancestor : 5

Note : Assumes the tree is a valid BST with distinct node values and that both p and q
exist in the BST. A node itself can be the LCA if one node is an ancestor of the other.
Returns nullptr if root is nullptr.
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

TreeNode *buildTree(vector<int> &data)
{
    if (data.size() == 0)
    {
        return nullptr;
    }
    int i = 0;
    TreeNode *root = new TreeNode(data[i++]);
    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty())
    {
        TreeNode *currNode = q.front();
        q.pop();

        if (data[i] == -1)
        {
            currNode->left = nullptr;
        }
        else
        {
            TreeNode *leftNode = new TreeNode(data[i]);
            currNode->left = leftNode;
            q.push(leftNode);
        }
        i++;
        if (data[i] == -1)
        {
            currNode->right = nullptr;
        }
        else
        {
            TreeNode *rightNode = new TreeNode(data[i]);
            currNode->right = rightNode;
            q.push(rightNode);
        }
        i++;
    }
    return root;
}

TreeNode *findNode(TreeNode *root, int value)
{
    if (root == nullptr || root->data == value)
    {
        return root;
    }

    if (value < root->data)
    {
        return findNode(root->left, value);
    }
    else
    {
        return findNode(root->right, value);
    }
}

/*
Algorithm Used : BST Property (Recursive)
Intuition : Use the BST property (binary search) to locate the common ancestor: if both
nodes are smaller than the current node, the common ancestor lies in the left subtree;
if both nodes are greater than the current node, it lies in the right subtree.
Otherwise, the nodes diverge (or one equals the current node), so the current node is
the closest common ancestor. Repeat these steps recursively.

Time Complexity : O(H)
Where H is the height of the BST (O(log N) for a balanced BST and O(N) in the worst
case for a skewed tree, where N is the number of nodes).

Aux. Space Req. : O(H)
For the recursion call stack (O(log N) balanced, O(N) worst case).

Note : Returns nullptr if root is nullptr. Assumes root is a valid BST and p, q are
non-null pointers to nodes in the tree.
*/
TreeNode *findCommonAncestor1(TreeNode *root, TreeNode *p, TreeNode *q)
{
    if (root == nullptr)
    {
        return root;
    }
    if (p->data < root->data && q->data < root->data)
    {
        return findCommonAncestor1(root->left, p, q);
    }

    if (p->data > root->data && q->data > root->data)
    {
        return findCommonAncestor1(root->right, p, q);
    }
    return root;
}

/*
Algorithm Used : BST Property (Iterative)
Intuition : This is the iterative implementation of the previous BST-property algorithm
to avoid using recursive stack space.

Time Complexity : O(H)
Where H is the height of the BST (O(log N) for a balanced BST and O(N) in the worst
case for a skewed tree, where N is the number of nodes).

Aux. Space Req. : O(1)

Note : Returns nullptr if root is nullptr. Bug in this code: the second branch uses
`if` instead of `else if`; after stepping left (`curr = curr->left`), it immediately
tests `p->data > curr->data && q->data > curr->data` on the updated `curr` (causing a
null-pointer dereference if `curr->left` is nullptr, or exiting early via `else` when
both nodes are still smaller than `curr->left->data`).
*/
TreeNode *findCommonAncestor2(TreeNode *root, TreeNode *p, TreeNode *q)
{
    TreeNode *curr = root;
    TreeNode *ans = root;

    while (curr != nullptr)
    {
        if (p->data < curr->data && q->data < curr->data)
        {
            ans = curr;
            curr = curr->left;
        }
        if (p->data > curr->data && q->data > curr->data)
        {
            ans = curr;
            curr = curr->right;
        }
        else
        {
            ans = curr;
            break;
        }
    }
    return ans;
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

    TreeNode *root = buildTree(tree);

    TreeNode *six = findNode(root, 6);

    TreeNode *three = findNode(root, 3);

    TreeNode *commonAncestor = findCommonAncestor2(root, three, six);

    cout << "The closest common ancestor of " << three->data << " and " << six->data << " is : "
         << commonAncestor->data;

    return 0;
}
