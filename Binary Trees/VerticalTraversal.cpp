/*
Problem Description : Given the root of a binary tree, return its vertical order
traversal from leftmost column to rightmost column, and from top to bottom within each
column.

for ex.
Tree :
      1
     / \
    2   3
   / \ / \
  4  5 6  7

Vertical Order Traversal :
4
2
1 5 6
3
7

Note : Root starts at coordinate (x = 0, y = 0); moving left gives (x - 1, y + 1) and
moving right gives (x + 1, y + 1). If multiple nodes share the same (x, y) coordinate
(e.g., 5 and 6 above), they are ordered by ascending node value. Assumes root is
non-null (passing nullptr will cause a null pointer dereference).
*/
#include <iostream>
#include <map>
#include <set>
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
Algorithm Used : Breadth First Search (BFS) with Coordinate Mapping
(std::map + std::multiset)
Intuition : Use a coordinate system to map tree nodes by their (x, y) coordinates,
with the root at (0, 0): moving left decreases x, moving right increases x, and moving
down increases y. Use level-order traversal (BFS) and store a multiset of node values
in a map along with their coordinates. The map ensures nodes are ordered from left to
right (lowest to highest order). A multiset is used because multiple nodes can share
the same value, and overlapping nodes at the same coordinate are stored in
smaller-to-larger order.

Time Complexity : O(N log N)
Where N is the number of nodes (each node performs map and multiset insertions taking
O(log N) total).

Aux. Space Req. : O(N)
For the queue, coordinate map, and output vector.

Note : Does not check for root == nullptr; passing an empty tree will dereference a
null pointer.
*/

vector<vector<int>> verticalTraversal(TreeNode *root)
{
    map<int, map<int, multiset<int>>> nodes;
    queue<pair<TreeNode *, pair<int, int>>> q;
    q.push({root, {0, 0}});

    while (!q.empty())
    {
        auto p = q.front();
        q.pop();
        TreeNode *node = p.first;
        int x = p.second.first, y = p.second.second;
        nodes[x][y].insert(node->data);
        if (node->left)
        {
            q.push({node->left, {x - 1, y + 1}});
        }
        if (node->right)
        {
            q.push({node->right, {x + 1, y + 1}});
        }
    }
    vector<vector<int>> ans;
    for (auto p : nodes)
    {
        vector<int> col;
        for (auto q : p.second)
        {
            col.insert(col.end(), q.second.begin(), q.second.end());
        }
        ans.push_back(col);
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

    cout << "Vertical Order Traversal : " << endl;
    vector<vector<int>> verticalOrder = verticalTraversal(root);
    display(verticalOrder);

    return 0;
}