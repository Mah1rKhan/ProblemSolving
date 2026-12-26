/*
Problem Description : Given the root of a binary tree, determine whether it is a
valid Binary Search Tree (BST). Return true if it is valid, and false otherwise.

for ex.
Binary Tree 1 :
        10
       /  \
      5    15
     / \   / \
    2   8 12  18

Output : true (Given Binary tree is a valid BST)

Binary Tree 2 :
        5
       / \
      1   4
         / \
        3   6

Output : false (4 and 3 in the right subtree are smaller than root 5)

Note : An empty tree (`nullptr`) or a single-node tree is considered a valid BST.
Standard BSTs enforce strict ordering (`left < node < right`), whereas
`validateBST` here uses non-strict range checks (`<=` / `>=`).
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
    if (value < leftRange || value > rightRange)
    {
        return false;
    }
    return checkValidity(root->left, leftRange, value) && checkValidity(root->right, value, rightRange);
}

/*
Algorithm Used : Top-Down DFS with Value Range Bounds
Intuition : Use range parameters to check validity: a node is valid if its value is
within the lower and upper limits (leftRange <= value <= rightRange). When moving
left, the upper limit becomes the current node value; when moving right, the lower
limit becomes the current node value. If the current node satisfies the condition,
recursively verify the left and right halves with the updated limits and AND their
results; otherwise return false.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree.

Aux. Space Req. : O(H)
Where H is the height of the binary tree (O(log N) balanced, O(N) worst case skewed),
for the recursion call stack.

Note : Returns true if `root` is nullptr. Uses non-strict comparisons
(`value < leftRange || value > rightRange`), so equal values (`left <= node <= right`)
are treated as valid instead of strictly `left < node < right`.
*/
bool validateBST(TreeNode *root)
{
    int leftRange = INT_MIN, rightRange = INT_MAX;
    return checkValidity(root, leftRange, rightRange);
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    bool isValid = validateBST(root);

    if (isValid)
    {
        cout << "Given Binary tree is a valid BST";
    }
    else
    {
        cout << "Given Binary tree is NOT a valid BST";
    }

    return 0;
}
