/*
Problem Description : Given the roots of two binary trees, return true if both
trees are identical (have the same structure and the same node values at every
position), and false otherwise.

for ex.
Tree 1 :
        1
       / \
      2   3
     / \
    4   5

Tree 2 :
        1
       / \
      2   3
     / \
    4   5

true (Both the trees are identical to each other)

Note : Two empty trees (both roots are nullptr) are considered identical and return
true. If only one tree is empty, they are not identical and return false.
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
Algorithm Used : Simultaneous Recursive Preorder Traversal (DFS)
Intuition : We can use any traversal (inorder / preorder / postorder) on both trees
simultaneously to check for equality of node values and equality of their structure.
Identical trees have the same traversal, while non-identical trees do not.

Time Complexity : O(min(N1, N2))
Where N1 and N2 are the number of nodes in the two trees (stops early on the first
mismatch; O(N) when both trees are identical with N nodes).

Aux. Space Req. : O(min(H1, H2))
For the recursion call stack, where H1 and H2 are the heights of the two trees
(O(log N) for balanced trees, O(N) worst case for skewed trees).

Note : Returns true if both root1 and root2 are nullptr.
*/

bool isIdentical(TreeNode *root1, TreeNode *root2)
{
    if (root1 == nullptr || root2 == nullptr)
    {
        return (root1 == root2);
    }
    return (root1->data == root2->data) && isIdentical(root1->left, root2->left) &&
           isIdentical(root1->right, root2->right);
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

    TreeNode *root2 = new TreeNode(1);
    root2->left = new TreeNode(2);
    root2->right = new TreeNode(3);
    root2->left->left = new TreeNode(4);
    root2->left->right = new TreeNode(5);
    root2->right->left = new TreeNode(6);
    root2->right->right = new TreeNode(7);

    bool isSame = isIdentical(root, root2);

    if (isSame)
    {
        cout << "Both the trees are identical to each other";
    }
    else
    {
        cout << "The trees are NOT identical to each other";
    }

    return 0;
}