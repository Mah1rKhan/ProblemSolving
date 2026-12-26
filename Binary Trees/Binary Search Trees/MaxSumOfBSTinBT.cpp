/*
Problem Description : Given the root of a binary tree, find and return the maximum
sum of node values among all subtrees that form a valid Binary Search Tree (BST).

for ex.
Binary Tree :
        1
       / \
      4   3
     / \ / \
    2  4 2  5
           / \
          4   6

Maximum Sum BST : 20 (subtree rooted at 3 with nodes 3, 2, 5, 4, 6)

Note : A single-node tree is a valid BST, and an empty subtree is treated as a valid
BST with sum 0 (so if all valid BST subtrees have negative sums, the result is 0). BST
validation uses strict inequality (left < node < right), so subtrees containing
duplicate values are invalid.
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

bool checkValidity(TreeNode *root, int leftRange, int rightRange)
{
    if (root == nullptr)
    {
        return true;
    }
    int value = root->data;
    if (value <= leftRange || value >= rightRange)
    {
        return false;
    }
    return checkValidity(root->left, leftRange, value) && checkValidity(root->right, value, rightRange);
}

bool validateBST(TreeNode *root)
{
    int leftRange = INT_MIN, rightRange = INT_MAX;
    return checkValidity(root, leftRange, rightRange);
}

int sum(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    return root->data + sum(root->left) +
           sum(root->right);
}

void maxSum(TreeNode *root, int &ans)
{
    if (root == nullptr)
    {
        return;
    }
    maxSum(root->left, ans);
    if (validateBST(root))
    {
        int currSum = sum(root);
        ans = max(currSum, ans);
    }
    maxSum(root->right, ans);
}

/*
Algorithm Used : Brute Force (Check BST Validity and Sum for Every Subtree via DFS)
Intuition : This is a brute force solution: traverse the tree via DFS and check the
BST validity of each subtree; if a subtree is a valid BST, compute the sum of all
nodes in that BST and update the maximum sum.

Time Complexity : O(N^2)
In the worst case, where N is the number of nodes in the binary tree (validates and
sums subtrees rooted at every node).

Aux. Space Req. : O(H)
Where H is the height of the binary tree (O(log N) balanced, O(N) worst case skewed),
for the recursion call stack.

Note : Returns 0 for an empty tree or when all valid BST subtrees have non-positive
sums. Because `validateBST` passes `INT_MIN` and `INT_MAX` as exclusive bounds to
`checkValidity`, nodes with values equal to `INT_MIN` or `INT_MAX` fail validation.
*/
int getMaxSum1(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    int ans = 0;

    maxSum(root, ans);
    return ans;
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    int maxS = getMaxSum1(root);

    cout << "Maximum sum of a BST in given Binary Tree : " << maxS;

    return 0;
}