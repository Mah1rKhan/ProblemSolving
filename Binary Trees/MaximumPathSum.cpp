/*
Problem Description : Given the root of a binary tree, find the maximum path sum
across any non-empty path in the tree. A path is a sequence of nodes connected by
parent-child edges with no repeated nodes, and it may start and end at any nodes (it
does not need to pass through the root).

for ex.
       -10
       /  \
     -2    3
     / \  / \
    4  5 6  -7

9 (path 6 -> 3 has sum 6 + 3 = 9)

Note : Node values may be negative, zero, or positive; at least one node must be
included in the path (even if all values are negative). Returns INT_MIN if the tree is
empty (root == nullptr).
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

int findMaxPathSum(TreeNode *root, int &maxSum)
{
    if (root == nullptr)
    {
        return 0;
    }
    int leftSum = max(0, findMaxPathSum(root->left, maxSum));
    int rightSum = max(0, findMaxPathSum(root->right, maxSum));
    maxSum = max(maxSum, leftSum + rightSum + root->data);
    return root->data + max(leftSum, rightSum);
}

/*
Algorithm Used : Recursive Depth First Search (Postorder DFS)
Intuition : Modify the max height algorithm to find the maximum path sum. Maintain a
variable maxSum for the best path seen at any node, compute leftSum and rightSum from
each subtree (clamped to 0 if negative via max(0, ...)), and update
maxSum = max(maxSum, leftSum + rightSum + root->data). Return
root->data + max(leftSum, rightSum) as the best single-branch path sum up to the parent.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited once).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for balanced
trees, O(N) worst case for skewed trees).

Note : Returns INT_MIN if root is nullptr (empty tree). Uses 32-bit signed int for
sums, so very large path sums may overflow.
*/
int maxPathSum(TreeNode *root)
{
    int maxSum = INT_MIN;
    findMaxPathSum(root, maxSum);
    return maxSum;
}

int main()
{
    TreeNode *root = new TreeNode(-10);
    root->left = new TreeNode(-2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(-7);

    int maxSum = maxPathSum(root);
    cout << "Max Path Sum : " << maxSum;

    return 0;
}