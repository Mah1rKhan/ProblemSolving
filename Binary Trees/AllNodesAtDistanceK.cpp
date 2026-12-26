/*
Problem Description : Given the root of a binary tree, a target node in the tree, and
an integer k, find all node values that are at distance k from the target node (moving
either downward to children or upward to parents).

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7
target = 7, k = 2

6 1

Note : Assumes root and target are non-null and target exists in the tree. Output order
is not guaranteed (depends on BFS traversal order). If k = 0, returns the target node's
value; if k < 0 or no nodes exist at distance k, returns an empty list.
*/
#include <iostream>
#include <unordered_map>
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

void markParents(TreeNode *root, unordered_map<TreeNode *, TreeNode *> &parentTracker)
{
    queue<TreeNode *> q;
    q.push(root);
    while (!q.empty())
    {
        TreeNode *current = q.front();
        q.pop();
        if (current->left)
        {
            parentTracker[current->left] = current;
            q.push(current->left);
        }
        if (current->right)
        {
            parentTracker[current->right] = current;
            q.push(current->right);
        }
    }
}

/*
Algorithm Used : Breadth First Search (BFS) with Parent Pointers
Intuition : Firstly mark parent pointers and store them in a map so we can move in
the upward direction also. Now use outward traversal from the target node: traverse
outwards (up, left, right from the target node) and keep storing unvisited nodes in a
queue. When we reach k distance, the nodes in the queue are the required nodes.

Time Complexity : O(N)
On average, where N is the number of nodes in the tree (O(N^2) worst case due to
unordered_map hash collisions).

Aux. Space Req. : O(N)
For parentTracker map, visited map, and BFS queue.

Note : Fails (null pointer dereference) if root or target is nullptr.
*/

vector<int> getKDistanceNodes(TreeNode *root, TreeNode *target, int k)
{
    unordered_map<TreeNode *, TreeNode *> parentTracker;
    markParents(root, parentTracker);

    unordered_map<TreeNode *, bool> visited;
    queue<TreeNode *> q;
    q.push(target);
    visited[target] = true;
    int currLevel = 0;

    while (!q.empty())
    {
        int size = q.size();
        if (currLevel == k)
        {
            break;
        }
        currLevel++;
        for (int i = 0; i < size; i++)
        {
            TreeNode *current = q.front();
            q.pop();
            if (current->left && !visited[current->left])
            {
                q.push(current->left);
                visited[current->left] = true;
            }
            if (current->right && !visited[current->right])
            {
                q.push(current->right);
                visited[current->right] = true;
            }
            if (parentTracker[current] && !visited[parentTracker[current]])
            {
                q.push(parentTracker[current]);
                visited[parentTracker[current]] = true;
            }
        }
    }
    vector<int> ans;
    while (!q.empty())
    {
        int val = q.front()->data;
        q.pop();
        ans.push_back(val);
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

    TreeNode *seven = root->right->right;

    int k = 2;

    vector<int> nodes = getKDistanceNodes(root, seven, k);
    display(nodes);

    return 0;
}