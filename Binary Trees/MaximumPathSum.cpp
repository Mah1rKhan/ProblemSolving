/*
Problem Description : Given the root of a binary tree, find the maximum path sum across any non-empty path in the tree. A path is a sequence of nodes connected by parent-child edges with no repeated nodes, and it may start and end at any nodes (it does not need to pass through the root).

for ex.
       -10
       /  \
     -2    3
     / \  / \
    4  5 6  -7

9 (path 6 -> 3 has sum 6 + 3 = 9)

Note : Node values may be negative, zero, or positive; at least one node must be included in the path (even if all values are negative). Returns INT_MIN if the tree is empty (root == nullptr).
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
Time Complexity : O(N), where N is the number of nodes in the binary tree (each node is visited once)
Aux. Space Req. : O(H) for the recursion call stack, where H is the height of the tree (O(log N) for balanced trees, O(N) worst case for skewed trees)
Note : Returns INT_MIN if root is nullptr (empty tree). Uses 32-bit signed int for sums, so very large path sums may overflow.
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