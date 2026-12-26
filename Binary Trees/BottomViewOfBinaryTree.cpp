/*
Problem Description : Given the root of a binary tree, return the nodes visible in
its bottom view, ordered from leftmost to rightmost horizontal position.

for ex.
Binary Tree :
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Bottom View : [4, 2, 6, 3, 7]

Note : Nodes are ordered by vertical line (horizontal distance from root, from
smallest to largest). When multiple nodes share the same vertical line and depth
(such as 5 and 6 at line 0), the rightmost/later node in level-order traversal is
kept. Returns an empty vector if the tree is empty.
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

/*
Algorithm Used : Breadth First Search (BFS / Level Order Traversal) with Vertical Line
Mapping
Intuition : Use the vertical traversal and top view concepts with level-order BFS
and horizontal line numbers (line - 1 for left, line + 1 for right). Whenever
another node comes at the same vertical line, replace the previous node value in the
map with the new node. The ordered map stores nodes from the leftmost line number
(lowest) to the rightmost line number (highest).

Time Complexity : O(N log W)
Where N is the number of nodes and W <= N is the number of distinct vertical lines
(O(N log N) worst case due to `std::map` lookups/insertions).

Aux. Space Req. : O(N)
Queue holds up to O(N) nodes at a level, plus `std::map` and output vector of size
W <= N.

Note : Returns an empty vector if `root` is nullptr. Because BFS processes each level
from left to right and overwrites `mpp[line]`, ties at the same vertical line and
depth keep the rightmost node.
*/
vector<int> getBottomView(TreeNode *root)
{
    vector<int> ans;
    if (root == nullptr)
    {
        return ans;
    }
    // Line no. , node value
    map<int, int> mpp;

    // TreeNode , line number
    queue<pair<TreeNode *, int>> q;

    q.push({root, 0});

    while (!q.empty())
    {
        auto it = q.front();
        q.pop();
        TreeNode *node = it.first;
        int line = it.second;
        mpp[line] = node->data;

        if (node->left)
        {
            q.push({node->left, line - 1});
        }
        if (node->right)
        {
            q.push({node->right, line + 1});
        }
    }

    for (auto it : mpp)
    {
        ans.push_back(it.second);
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

    vector<int> bottomView = getBottomView(root);
    display(bottomView);

    return 0;
}