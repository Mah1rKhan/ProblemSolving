/*
Problem Description : Given the root of a binary tree, return the nodes visible in
its top view, ordered from leftmost to rightmost horizontal position.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

4 2 1 3 7

Note : Nodes are ordered by vertical line (horizontal distance from root, from smallest
to largest). At each vertical line, only the topmost node is included; when multiple
nodes share the same vertical line and depth, the leftmost one in level-order traversal
is kept. Returns an empty vector if the tree is empty (root == nullptr).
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
Intuition : Use the vertical traversal concept with BFS, storing the x-coordinate
(vertical line number) for each node. Store only the first node at that line
coordinate; otherwise ignore it. The map stores nodes from the leftmost line number
(lowest) to the rightmost line number (highest).

Time Complexity : O(N log W)
Where N is the number of nodes and W <= N is the number of distinct vertical lines
(O(N log N) worst case due to std::map lookups/insertions).

Aux. Space Req. : O(N)
BFS queue holds up to O(N) nodes at a level, plus std::map and output vector of size
W <= N.

Note : Returns an empty vector if root is nullptr. Because BFS processes each level
from left to right and only inserts when mpp.find(line) == mpp.end(), ties at the same
vertical line and depth keep the leftmost node.
*/
vector<int> getTopView(TreeNode *root)
{
    vector<int> ans;
    if (root == nullptr)
    {
        return ans;
    }
    // Line , node value
    map<int, int> mpp;

    // TreeNode , line
    queue<pair<TreeNode *, int>> q;
    q.push({root, 0});

    while (!q.empty())
    {
        auto it = q.front();
        q.pop();
        TreeNode *node = it.first;
        int line = it.second;
        if (mpp.find(line) == mpp.end())
        {
            mpp[line] = node->data;
        }

        if (node->left != nullptr)
        {
            q.push({node->left, line - 1});
        }
        if (node->right != nullptr)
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

    vector<int> topView = getTopView(root);
    display(topView);

    return 0;
}