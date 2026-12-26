/*
Problem Description : Given the root of a binary tree, check whether the tree is
symmetric around its center (i.e., whether its left subtree and right subtree are
mirror images of each other).

for ex.
        1
       / \
      2   2
     / \ / \
    3  4 4  3

true (Given Tree is symmetric)

Note : Assumes the tree is non-empty (root != nullptr); passing root == nullptr causes
a null-pointer dereference because isSymmetric directly accesses root->left and
root->right.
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

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

bool checkSymmeric(TreeNode *root1, TreeNode *root2)
{
    if (root1 == nullptr || root2 == nullptr)
    {
        return (root1 == root2);
    }

    if (root1->data != root2->data)
    {
        return false;
    }
    return checkSymmeric(root1->left, root2->right) && checkSymmeric(root1->right, root2->left);
}

/*
Algorithm Used : Simultaneous Recursive Mirror DFS (Preorder Comparison)
Intuition : 1. Symmetric things have the same mirror image.
2. A mirror flips directions, making right point to left and left point to right.
Traverse the left half and right half of the tree in preorder symmetrically to check
for symmetry (i.e., if one goes left, the other goes right).

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (visits each node at most once and
stops early on the first mismatch).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for balanced
trees, O(N) worst case for skewed trees).

Note : Does not check for root == nullptr before accessing root->left and root->right,
so it fails (null-pointer dereference) on an empty tree.
*/
bool isSymmetric(TreeNode *root)
{
    return checkSymmeric(root->left, root->right);
}

int main()
{
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(2);
    root->left->left = new TreeNode(3);
    root->left->right = new TreeNode(4);
    root->right->left = new TreeNode(4);
    root->right->right = new TreeNode(3);

    bool symmetric = isSymmetric(root);

    if (symmetric)
    {
        cout << "Given Tree is symmetric";
    }
    else
    {
        cout << "Given Tree is NOT symmetric";
    }

    return 0;
}