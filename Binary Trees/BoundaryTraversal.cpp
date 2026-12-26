/*
Problem Description : Given the root of a binary tree, find and return its
anti-clockwise boundary traversal starting from the root: the root (if it is not a
leaf), the left boundary from top to bottom (excluding leaves), all leaf nodes from
left to right, and the right boundary from bottom to top (excluding leaves and the
root).

for ex.
Binary Tree :
        1
      /   \
     2     3
    / \   / \
   4   5 6   7
      / \   / \
     15 30 8   9

Boundary Traversal : [1, 2, 4, 15, 30, 6, 8, 9, 7, 3]

Note : Assumes root is non-null (an empty tree is not handled safely). For a
single-node tree, that node is returned once. Leaf nodes on the left or right
boundary are included only once during the leaf traversal.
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

bool isLeaf(TreeNode *root)
{
    return (root->left == nullptr && root->right == nullptr);
}

void addLeftBoundary(TreeNode *root, vector<int> &ans)
{
    TreeNode *currNode = root->left;
    while (currNode != nullptr)
    {
        if (!isLeaf(currNode))
        {
            ans.push_back(currNode->data);
        }
        // Keep going downward in left direction
        if (currNode->left != nullptr)
        {
            currNode = currNode->left;
        }
        // if left doesnt exist , right node is part of boundary
        else
        {
            currNode = currNode->right;
        }
    }
}

void addRightBoundary(TreeNode *root, vector<int> &ans)
{
    TreeNode *currNode = root->right;
    vector<int> temp;
    while (currNode != nullptr)
    {
        if (!isLeaf(currNode))
        {
            temp.push_back(currNode->data);
        }
        // Keep going down in right direction
        if (currNode->right != nullptr)
        {
            currNode = currNode->right;
        }
        // if right does not exist, left node is part of boundary
        else
        {
            currNode = currNode->left;
        }
    }

    // Insert in reverse order
    for (int i = temp.size() - 1; i >= 0; i--)
    {
        ans.push_back(temp[i]);
    }
}

void addLeafNodes(TreeNode *root, vector<int> &ans)
{
    // Add leaf nodes from left to right
    if (isLeaf(root))
    {
        ans.push_back(root->data);
        return;
    }
    if (root->left != nullptr)
    {
        addLeafNodes(root->left, ans);
    }
    if (root->right != nullptr)
    {
        addLeafNodes(root->right, ans);
    }
}

/*
Algorithm Used : Anti-Clockwise Boundary Traversal (Iterative Left/Right Boundary +
Recursive DFS for Leaves)
Intuition : Follow these steps:
1. Add root if it is not a leaf node.
2. Add all left boundary nodes from top to bottom excluding leaf nodes.
3. Add all leaf nodes from left to right.
4. Add all right boundary nodes from bottom to top (reverse of top to bottom),
excluding leaf nodes.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (O(H) for left and right boundaries,
O(N) for leaf traversal).

Aux. Space Req. : O(H)
Excluding the output vector, where H is the height of the binary tree (for
`addLeafNodes` recursion stack and `temp` vector in `addRightBoundary`; O(N) worst case
for a skewed tree or including output).

Note : Assumes `root != nullptr`; passing `nullptr` causes a null-pointer dereference
in `isLeaf(root)` and the boundary helpers.
*/
vector<int> boundaryTraversal(TreeNode *root)
{
    vector<int> ans;
    if (!isLeaf(root))
    {
        ans.push_back(root->data);
    }
    addLeftBoundary(root, ans);
    addLeafNodes(root, ans);
    addRightBoundary(root, ans);
    return ans;
}
int main()
{
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    TreeNode *five = root->left->right;
    five->left = new TreeNode(15);
    five->right = new TreeNode(30);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);
    TreeNode *seven = root->right->right;
    seven->right = new TreeNode(9);
    seven->left = new TreeNode(8);

    vector<int> boundary = boundaryTraversal(root);
    display(boundary);

    return 0;
}