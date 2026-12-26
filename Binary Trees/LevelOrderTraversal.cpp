/*
Problem Description : Given the root of a binary tree, return its level order
traversal (the node values at each level from left to right, ordered from top level
to bottom level).

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

1
2 3
4 5 6 7

Note : If the tree is empty (root == nullptr), returns an empty 2D list.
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
Algorithm Used : Breadth First Search (BFS) / Level Order Traversal using Queue
Intuition : Use a queue to store nodes of a particular level from left to right,
popping each node from the front to build the current level and pushing its children
for the next level.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited and processed
once).

Aux. Space Req. : O(N)
In the worst case for the queue (holds at most one level, up to (N + 1) / 2 nodes in
a balanced tree), plus O(N) for the returned 2D vector.

Note : Returns an empty vector if root is nullptr.
*/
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

    vector<vector<int>> levelOrder = levelOrderTraversal(root);
    display(levelOrder);

    return 0;
}