/*
Problem Description : Given the root of a binary tree, return the values of the
nodes visible from the left side when looking at the tree from left to right (the
first node at each level from top to bottom).

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7
        \
         8

1 2 4 8

Note : If the tree is empty (root == nullptr), returns an empty list.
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

void leftView(TreeNode *root, int level, vector<int> &ans)
{
    if (root == nullptr)
    {
        return;
    }
    if (level == ans.size())
    {
        ans.push_back(root->data);
    }
    leftView(root->left, level + 1, ans);
    leftView(root->right, level + 1, ans);
}

/*
Algorithm Used : Recursive Depth First Search (Root-Left-Right Preorder Traversal)
Intuition : Use recursive traversal from left to right while maintaining the current
level and ans vector. Whenever we visit the first node of a new level, ans.size()
equals the current level (e.g., at level 0, size == 0), so we push the first node of
that level.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited once).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for
balanced trees, O(N) worst case for skewed trees), excluding the output vector of
size O(H).

Note : Returns an empty vector if root is nullptr.
*/

vector<int> getLeftSideView1(TreeNode *root)
{
    vector<int> ans;
    int level = 0;

    leftView(root, level, ans);

    return ans;
}

/*
Algorithm Used : Breadth First Search (Level Order Traversal using Queue)
Intuition : Do level order traversal along with level numbers from 0 onwards,
visiting left to right. Whenever level == ans.size(), push the node value; otherwise
ignore it. This works because at every level, level == ans.size() holds only once,
for the first node from the left.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is enqueued and
dequeued once).

Aux. Space Req. : O(W)
For the BFS queue, where W is the maximum width of the tree (O(N) in the worst case
for a full/complete tree), excluding the output vector of size O(H).

Note : Returns an empty vector if root is nullptr.
*/

vector<int> getLeftSideView2(TreeNode *root)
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
        if (node->left != nullptr)
        {
            q.push({node->left, level + 1});
        }
        if (node->right != nullptr)
        {
            q.push({node->right, level + 1});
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

    vector<int> leftSideView = getLeftSideView2(root);
    display(leftSideView);

    return 0;
}
