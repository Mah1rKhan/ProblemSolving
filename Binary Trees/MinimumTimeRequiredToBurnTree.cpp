/*
Problem Description : Given the root of a binary tree and the value of a starting
target node, find the minimum time required to burn the entire tree if fire starts at
the target node at time 0. In each unit of time, fire spreads from every currently
burning node to its unburned left child, right child, and parent.

for ex.
        1
       / \
      2   3
     /   / \
    4   5   6
     \       \
      7       8
start = 1

3

Note : Assumes root is non-null, the start value exists in the tree, and node values
are unique (at least for identifying the target). If the tree has only a single node
matching start, returns 0.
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

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void markParents(TreeNode *root, unordered_map<TreeNode *, TreeNode *> &parentTracker,
                 TreeNode *&target, int targetValue)
{
    queue<TreeNode *> q;
    q.push(root);
    while (!q.empty())
    {
        TreeNode *currNode = q.front();
        q.pop();

        if (currNode->data == targetValue)
        {
            target = currNode;
        }

        if (currNode->left)
        {
            parentTracker[currNode->left] = currNode;
            q.push(currNode->left);
        }
        if (currNode->right)
        {
            parentTracker[currNode->right] = currNode;
            q.push(currNode->right);
        }
    }
}

/*
Algorithm Used : Breadth First Search (BFS) with Parent Pointers
Intuition : First, mark parent pointers for every node using BFS so we can also move
upward, and locate the target node with value start during this pass. Then run an
outward level-order traversal (BFS) starting from the target node, spreading to each
unvisited left child, right child, and parent; each level where fire spreads takes 1
unit of time.

Time Complexity : O(N)
On average, where N is the number of nodes in the binary tree (O(N^2) worst case due
to unordered_map hash collisions).

Aux. Space Req. : O(N)
For the parentTracker map, visited map, and BFS queues.

Note : Fails (null pointer dereference) if root is nullptr or if start does not exist
in the tree. If duplicate nodes have value start, the last one seen in level-order
traversal is chosen as the target.
*/

int minAmountOfTime(TreeNode *root, int start)
{
    int ans = 0;
    TreeNode *target = nullptr;
    unordered_map<TreeNode *, TreeNode *> parentTracker;
    markParents(root, parentTracker, target, start);

    // Bonus point if target node is root node , ans = max Height of the tree
    unordered_map<TreeNode *, bool> visited;
    queue<TreeNode *> q;
    q.push(target);
    visited[target] = true;

    while (!q.empty())
    {
        int size = q.size();
        int flag = 0;
        for (int i = 0; i < size; i++)
        {
            TreeNode *currNode = q.front();
            q.pop();

            if (currNode->left != nullptr && !visited[currNode->left])
            {
                q.push(currNode->left);
                visited[currNode->left] = true;
                flag = 1;
            }
            if (currNode->right != nullptr && !visited[currNode->right])
            {
                q.push(currNode->right);
                visited[currNode->right] = true;
                flag = 1;
            }
            if (parentTracker[currNode] && !visited[parentTracker[currNode]])
            {
                q.push(parentTracker[currNode]);
                visited[parentTracker[currNode]] = true;
                flag = 1;
            }
        }
        if (flag)
        {
            ans++;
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
    root->right->left = new TreeNode(5);
    root->right->right = new TreeNode(6);
    root->right->right->right = new TreeNode(8);
    root->left->left->right = new TreeNode(7);

    int target = 1;
    int minTime = minAmountOfTime(root, target);
    cout << "Minimum Amount of time to burn tree from target node " << target << " : " << minTime
         << " units";

    return 0;
}
