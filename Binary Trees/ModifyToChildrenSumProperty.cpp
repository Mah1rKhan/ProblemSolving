/*
Problem Description : Given the root of a binary tree, modify the tree in-place so
that every non-leaf node satisfies the children sum property: each node's value equals
the sum of its left and right child values (treating a missing child as 0), using only
+1 increments (no decrements allowed).

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Modified tree :
        22
       /  \
      9    13
     / \   / \
    4   5 6   7

Note : Modifies the tree in-place. Leaf nodes have no children and remain unchanged. If
the tree is empty (root == nullptr), nothing is changed. Assumes non-negative node
values.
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
Algorithm Used : Recursive Depth First Search (Top-Down Adjustment with Bottom-Up
Reassignment)
Intuition : Recursively adjust nodes top-down and reassign parent values while
backtracking. Compute the sum of child values at root: if sum >= root->data, set
root->data = sum; otherwise update existing children (intended to copy root->data so
values only increase, though this implementation assigns sum). Recurse on both
subtrees, then reassign non-leaf root->data to the new sum of its children.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited once).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for balanced
trees, O(N) worst case for skewed trees).

Note : Modifies the tree in-place; does nothing if root is nullptr. Caveat in this
implementation: when sum < root->data, existing children are assigned sum instead of
root->data, which can cause root->data (and children if negative values are present) to
decrease on backtracking instead of only incrementing.
*/
void modifyTree(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    int sum = 0;

    if (root->left)
    {
        sum += root->left->data;
    }
    if (root->right)
    {
        sum += root->right->data;
    }

    if (sum >= root->data)
    {
        root->data = sum;
    }
    else
    {
        if (root->left)
        {
            root->left->data = sum;
        }
        if (root->right)
        {
            root->right->data = sum;
        }
    }
    modifyTree(root->left);
    modifyTree(root->right);

    int tot = 0;
    if (root->left)
    {
        tot += root->left->data;
    }
    if (root->right)
    {
        tot += root->right->data;
    }
    if (root->left || root->right)
    {
        root->data = tot;
    }
}

void display(vector<vector<int>> &levels)
{
    for (auto level : levels)
    {
        for (auto ele : level)
        {
            cout << ele << ' ';
        }
        cout << endl;
    }
    cout << endl;
}

// This is just for display purpose only
vector<vector<int>> levelOrderTraversal(TreeNode *root)
{
    vector<vector<int>> ans;
    if (root == nullptr)
    {
        return ans;
    }

    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty())
    {
        int size = q.size();
        vector<int> currLevel;

        for (int i = 0; i < size; i++)
        {
            TreeNode *currRoot = q.front();
            q.pop();

            if (currRoot->left)
            {
                q.push(currRoot->left);
            }
            if (currRoot->right)
            {
                q.push(currRoot->right);
            }
            currLevel.push_back(currRoot->data);
        }
        ans.push_back(currLevel);
    }
    return ans;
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

    vector<vector<int>> levelOrder1 = levelOrderTraversal(root);
    cout << "Original tree : " << endl;
    display(levelOrder1);

    modifyTree(root);

    vector<vector<int>> levelOrder2 = levelOrderTraversal(root);
    cout << "Modified tree : " << endl;
    display(levelOrder2);

    return 0;
}
