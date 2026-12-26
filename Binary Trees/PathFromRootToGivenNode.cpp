/*
Problem Description : Given the root of a binary tree and an integer x, find and return
the path of node values from the root to the node with value x.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

x = 7
Output : 1 3 7

Note : Returns an empty vector if the tree is empty (root == nullptr) or if no node
has value x. If multiple nodes have value x, the first path found in preorder (left
subtree before right subtree) is returned.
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

bool getPath(TreeNode *root, int x, vector<int> &path)
{
    if (root == nullptr)
    {
        return false;
    }
    path.push_back(root->data);
    if (root->data == x)
    {
        return true;
    }
    if (getPath(root->left, x, path) || getPath(root->right, x, path))
    {
        return true;
    }
    path.pop_back();
    return false;
}

/*
Algorithm Used : Recursive Depth First Search (Preorder Traversal with Backtracking)
Intuition : Use recursive preorder traversal to go deep into paths. During traversal,
keep taking nodes into the answer path; if we reach the end (null children) without
finding x, the node does not exist in that path so we remove the added nodes and try a
different path. If we find the correct path, we keep all the nodes that came during
that path to get the path to the given node.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited at most once).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for balanced
trees, O(N) worst case for skewed trees), excluding the returned path vector of size
O(H).

Note : Returns an empty vector if root is nullptr or if x is not found in the tree; if
duplicate values equal to x exist, returns the first path encountered in preorder.
*/
vector<int> rootToNodePath(TreeNode *root, int x)
{
    vector<int> path;
    if (root == nullptr)
    {
        return path;
    }
    getPath(root, x, path);
    return path;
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

    int x = 7;
    vector<int> path = rootToNodePath(root, 7);
    display(path);

    return 0;
}