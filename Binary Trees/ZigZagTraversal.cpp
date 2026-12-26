/*
Problem Description : Given the root of a binary tree, return its level-by-level
zigzag (spiral) traversal, alternating direction at each level starting from left to
right at the root level.

for ex.
Tree :
      1
     / \
    2   3
   / \ / \
  4  5 6  7

ZigZag Traversal :
1
3 2
4 5 6 7

Note : Level 0 is traversed left-to-right, level 1 right-to-left, level 2
left-to-right, and so on. If the tree is empty (root == nullptr), an empty 2D vector
is returned.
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

/*
Algorithm Used : Breadth First Search (BFS) / Level Order Traversal with Level Reversal
Intuition : Use a queue to store nodes of a particular level from left to right,
popping from the front to get level order. Use a flag to alternate directions and
reverse the current level for every alternate level (when flag is false) to get zigzag
traversal.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited once and
alternate levels are reversed).

Aux. Space Req. : O(N)
For the BFS queue (up to O(W) at the widest level, where W <= N) and the output 2D
vector.
*/
vector<vector<int>> zigZagTraversal1(TreeNode *root)
{
    vector<vector<int>> ans;
    if (root == nullptr)
    {
        return ans;
    }

    bool flag = true;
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
        if (flag == false)
        {
            reverse(currLevel.begin(), currLevel.end());
        }
        ans.push_back(currLevel);
        flag = !flag;
    }
    return ans;
}

/*
Algorithm Used : Breadth First Search (BFS) / Level Order Traversal with Direct Index
Placement
Intuition : This is an improved version of the previous function that avoids calling
reverse. Use an index variable (i when flag is true, size - i - 1 when false) to
smartly insert elements in left-to-right or right-to-left order directly, avoiding
reversing on alternate levels.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (avoids reversing alternate levels by
computing target indices directly).

Aux. Space Req. : O(N)
For the BFS queue (up to O(W) at the widest level, where W <= N) and the output 2D
vector.
*/

vector<vector<int>> zigZagTraversal2(TreeNode *root)
{
    vector<vector<int>> ans;
    if (root == nullptr)
    {
        return ans;
    }

    bool flag = true;
    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty())
    {
        int size = q.size();
        vector<int> currLevel(size);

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
            int index = (flag) ? i : size - i - 1;
            currLevel[index] = currRoot->data;
        }
        ans.push_back(currLevel);
        flag = !flag;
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

    vector<vector<int>> zigZagOrder = zigZagTraversal2(root);
    display(zigZagOrder);

    return 0;
}