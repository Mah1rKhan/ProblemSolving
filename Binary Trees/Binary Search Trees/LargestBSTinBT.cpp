/*
Problem Description : Given the root of a Binary Tree, find the largest Binary Search
Tree (BST) subtree inside it and return the number of nodes in that BST.

for ex.
Binary Tree:
        10
       /  \
      5    15
     / \     \
    1   8     7

Largest BST size = 3 (the subtree rooted at 5: nodes 1, 5, 8; the whole tree and right
subtree rooted at 15 are not valid BSTs because 7 < 15)

Note : A single-node subtree is a valid BST of size 1, and an empty tree has size 0
(note: largestBST1 initializes ans = 1 and returns 1 for an empty tree, whereas
largestBST2 returns 0). Assumes strictly unique values within any valid BST
(left < root < right).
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

int countNodes(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void largest(TreeNode *root, int &ans)
{
    if (root == nullptr)
    {
        return;
    }

    if (validateBST(root))
    {
        int nodes = countNodes(root);
        ans = max(ans, nodes);
        return;
    }
    largest(root->left, ans);
    largest(root->right, ans);
}

/*
Algorithm Used : Brute Force (Top-Down BST Validation per Subtree)
Intuition : This is a brute force solution: validate every subtree for the BST
condition; if a subtree is a valid BST, count the number of nodes in it and store the
maximum node count in ans.

Time Complexity : O(N^2)
In the worst case, where N is the number of nodes in the binary tree.

Aux. Space Req. : O(H)
Where H is the height of the binary tree (O(log N) balanced, O(N) worst case skewed)
for the recursion call stack.

Note : Bug for empty tree: initializes ans = 1, so it returns 1 instead of 0 when
root == nullptr. Uses INT_MIN and INT_MAX as exclusive range bounds in validateBST, so
nodes with value INT_MIN or INT_MAX fail validation. Requires strict inequality (no
duplicate values in a valid BST).
*/
int largestBST1(TreeNode *root)
{
    // code here
    int ans = 1;

    largest(root, ans);
    return ans;
}

class NodeValue
{
public:
    int maxNode, minNode, maxSize;

    NodeValue(int minNode, int maxNode, int maxSize)
    {
        this->maxNode = maxNode;
        this->minNode = minNode;
        this->maxSize = maxSize;
    }
};

NodeValue getLargestBST(TreeNode *root)
{
    // An empty tree is a BST of size 0
    if (root == nullptr)
    {
        return NodeValue(INT_MAX, INT_MIN, 0);
    }

    // Get values from left and right subtrees of the current tree
    auto left = getLargestBST(root->left);
    auto right = getLargestBST(root->right);

    // Current node is greater than maxNode in left and smaller than minNode in right
    // It is a BST
    if (left.maxNode < root->data && root->data < right.minNode)
    {
        return NodeValue(min(root->data, left.minNode), max(root->data, right.maxNode),
                         left.maxSize + right.maxSize + 1);
    }

    // Otherwise return [-inf, inf] so that parent can't be a valid BST
    return NodeValue(INT_MIN, INT_MAX, max(left.maxSize, right.maxSize));
}

/*
Algorithm Used : Bottom-Up Postorder Traversal (Min/Max/Size Tracking)
Intuition : Use a data structure (NodeValue) to store the lower limit, upper limit, and
maxSize of each subtree. If the current node is greater than the largest node in the
left subtree and smaller than the smallest node in the right subtree, the subtree
satisfies the BST condition; recursively do this in postorder for all subtrees and
update the lower bound, upper bound, and maxSize (or propagate maxSize with invalid
bounds otherwise).

Time Complexity : O(N)
Where N is the number of nodes in the binary tree.

Aux. Space Req. : O(H)
Where H is the height of the binary tree (O(log N) balanced, O(N) worst case skewed)
for the recursion call stack.

Note : Returns 0 for an empty tree (root == nullptr). Uses INT_MIN and INT_MAX as
sentinel bounds for empty or invalid subtrees, so node values equal to INT_MIN or
INT_MAX can break BST comparisons. Requires strict inequality
(left.maxNode < root->data < right.minNode).
*/
int largestBST2(TreeNode *root)
{
    return getLargestBST(root).maxSize;
}

int main()
{

    vector<int> tree = {20, 15, 40, 14, 18, 30, 60, -1, 17, 16, 19, -1, -1, 50,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    int largestSize = largestBST1(root);
    cout << "The size of the Largest BST in given Binary Tree : " << largestSize << " Node(s)";

    return 0;
}