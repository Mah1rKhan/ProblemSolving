/*
Problem Description : Given the root of a Binary Search Tree (BST) and an integer
target, find the inorder successor of target in the BST (the smallest node value
strictly greater than target). Return -1 if no inorder successor exists.

for ex.
BST:
        10
       /  \
      5    15
     / \   / \
    2   8 12 18
target = 7

Inorder successor = 8 (smallest value > 7; works even though 7 is not in the BST)

Note : Returns -1 if the tree is empty or if no node has a value strictly greater than
target. Assumes distinct node values (if duplicates exist, equal values are skipped
because the search seeks the smallest value > target). Uses -1 as the "not found"
sentinel.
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

/*
Algorithm Used : Iterative Binary Search on BST
Intuition : Use binary search to find the successor, as the inorder traversal follows
left, root, right. If target < curr->data, keep updating the successor along the way
and move left; otherwise move right.

Time Complexity : O(H)
Where H is the height of the BST (O(log N) for a balanced BST, O(N) worst case for a
skewed BST, where N is the number of nodes).

Aux. Space Req. : O(1)

Note : Finds the smallest node value strictly greater than target (does not require
target to exist in the BST). Returns -1 if root == nullptr or if no node value is
greater than target. Assumes distinct node values and that -1 indicates "not found".
*/
int getSuccessor(TreeNode *root, int target)
{
    int ans = -1;
    TreeNode *curr = root;

    while (curr != nullptr)
    {
        if (target < curr->data)
        {
            ans = curr->data;
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }
    return ans;
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    int target = 7;
    int successor = getSuccessor(root, target);

    if (successor != -1)
    {
        cout << "The In order successor of target node " << target << " is : " << successor;
    }
    else
    {
        cout << "The In order successor of target node " << target << " does NOT exist";
    }

    return 0;
}
