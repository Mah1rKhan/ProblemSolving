/*
Problem Description : Given the root of a binary tree, find its maximum width across
all levels. The width of a level is the length between its leftmost and rightmost
non-null nodes, counting any null nodes that would appear between them in a complete
binary tree at that level.

for ex.
        1
       / \
      2   3
     /   / \
    4   6   7

4

Note : Null positions before the leftmost non-null node or after the rightmost non-null
node on a level are not counted (level 2 above is [4, null, 6, 7], which has width 4).
If the tree is empty (root == nullptr), returns 0.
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
Algorithm Used : Breadth First Search (BFS) / Level Order Traversal with Normalized
Heap-Style Indexing
Intuition : Use level order traversal and assign each node an index id (starting at 0
for the root). Normally, if the current node has id i, its left child gets 2 * i + 1
and its right child gets 2 * i + 2, which overflows when there are many levels. To
prevent this, subtract the minimum id (mini) of the current level so currId = i - mini,
then assign left = 2 * currId + 1 and right = 2 * currId + 2. The maximum width across
all levels is the max of (rightmost node id - leftmost node id + 1) at each level.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited once).

Aux. Space Req. : O(N)
In the worst case for the BFS queue (holds at most one level, up to (N + 1) / 2
nodes).

Note : Subtracts each level's minimum index to keep indices bounded on skewed trees,
but signed 32-bit int overflow can still occur if 2 * currId + 2 exceeds INT_MAX
(e.g., wide deep trees with >= 31 levels). Returns 0 if root is nullptr.
*/

int getWidth(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    int ans = 0;
    queue<pair<TreeNode *, int>> q;
    q.push({root, 0});

    while (!q.empty())
    {
        int size = q.size();
        auto it = q.front();
        int mini = it.second;
        int first, last;

        for (int i = 0; i < size; i++)
        {
            auto it = q.front();
            q.pop();
            int currId = it.second - mini;
            TreeNode *node = it.first;
            if (i == 0)
            {
                first = currId;
            }
            if (i == size - 1)
            {
                last = currId;
            }
            if (node->left != nullptr)
            {
                q.push({node->left, 2 * currId + 1});
            }
            if (node->right != nullptr)
            {
                q.push({node->right, 2 * currId + 2});
            }
        }
        ans = max(ans, last - first + 1);
    }
    return ans;
}

int main()
{
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    // root->left->right = new TreeNode(5);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);

    int width = getWidth(root);

    cout << "Maximum Width of the tree : " << width;

    return 0;
}