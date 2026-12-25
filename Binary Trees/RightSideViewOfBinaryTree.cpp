/*
Problem Description : Given the root of a binary tree, return the values of the nodes visible from the right side when looking at the tree from right to left (the rightmost node at each level from top to bottom).

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7
        \
         8

1 3 7 8

Note : If the tree is empty (root == nullptr), returns an empty vector.
*/
#include <iostream>
#include <map>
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

void rightView(TreeNode *root, int level, vector<int> &ans)
{
    if (root == nullptr)
    {
        return;
    }
    if (level == ans.size())
    {
        ans.push_back(root->data);
    }
    rightView(root->right, level + 1, ans);
    rightView(root->left, level + 1, ans);
}

/*
Algorithm Used : Recursive Depth First Search (Root-Right-Left Reverse Preorder Traversal)
Time Complexity : O(N), where N is the number of nodes in the binary tree (each node is visited once)
Aux. Space Req. : O(H) for the recursion call stack, where H is the height of the tree (O(log N) for balanced trees, O(N) worst case for skewed trees), excluding the output vector of size O(H)
Note : Returns an empty vector if root is nullptr.
*/

vector<int> getRightSideView1(TreeNode *root)
{
    vector<int> ans;
    int level = 0;

    rightView(root, level, ans);

    return ans;
}

/*
Algorithm Used : Breadth First Search (Level Order Traversal using Queue, Right-to-Left)
Time Complexity : O(N), where N is the number of nodes in the binary tree (each node is enqueued and dequeued once)
Aux. Space Req. : O(W) for the BFS queue, where W is the maximum width of the tree (O(N) in the worst case for a full/complete tree), excluding the output vector of size O(H)
Note : Returns an empty vector if root is nullptr.
*/

vector<int> getRightSideView2(TreeNode *root)
{
    vector<int> ans;
    if (root == nullptr)
    {
        return ans;
    }
    // TreeNode , level
    queue<pair<TreeNode *, int>> q;
    q.push({root, 0});

    while (!q.empty())
    {
        auto it = q.front();
        q.pop();
        TreeNode *node = it.first;
        int level = it.second;
        if (level == ans.size())
        {
            ans.push_back(node->data);
        }
        if (node->right != nullptr)
        {
            q.push({node->right, level + 1});
        }
        if (node->left != nullptr)
        {
            q.push({node->left, level + 1});
        }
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
    TreeNode *five = root->left->right;
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);
    five->right = new TreeNode(8);

    vector<int> rightSideView = getRightSideView1(root);
    display(rightSideView);

    return 0;
}
