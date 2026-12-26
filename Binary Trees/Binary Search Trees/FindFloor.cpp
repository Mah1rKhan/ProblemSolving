/*
Problem Description : Given the root of a Binary Search Tree (BST) and an integer key,
find the floor of key in the BST. The floor is the largest node value in the BST that
is less than or equal to key. Return -1 if no such value exists.

for ex.
BST:
        10
       /  \
      5    15
     / \   / \
    2   8 12 18
key = 13

Floor = 12 (largest value <= 13)

Note : Returns -1 if the tree is empty or if all values in the BST are greater than
key. Because -1 is used as the "not found" sentinel, a genuine floor value of -1
cannot be distinguished from a missing floor.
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

TreeNode *buildTree(vector<int> &data)
{
    if (data.size() == 0)
    {
        return nullptr;
    }
    int i = 0;
    TreeNode *root = new TreeNode(data[i++]);
    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty())
    {
        TreeNode *currNode = q.front();
        q.pop();

        if (data[i] == -1)
        {
            currNode->left = nullptr;
        }
        else
        {
            TreeNode *leftNode = new TreeNode(data[i]);
            currNode->left = leftNode;
            q.push(leftNode);
        }
        i++;
        if (data[i] == -1)
        {
            currNode->right = nullptr;
        }
        else
        {
            TreeNode *rightNode = new TreeNode(data[i]);
            currNode->right = rightNode;
            q.push(rightNode);
        }
        i++;
    }
    return root;
}

/*
Algorithm Used : Iterative Binary Search on BST
Intuition : Use binary search on BST:
1. If node value == key, node value is the floor.
2. If key > node value, the current node value can be a possible answer, so we store
   it and move right to find the maximum value <= key.
3. If key < node value, we repeat steps 1 and 2 in the left subtree.

Time Complexity : O(H)
Where H is the height of the BST (O(log N) for a balanced BST, O(N) worst case for a
skewed BST, where N is the number of nodes).

Aux. Space Req. : O(1)

Note : Returns -1 if root == nullptr or if no node has value <= key. Assumes -1 is not
relied upon as a valid floor value since -1 indicates "not found".
*/
int findFloor(TreeNode *root, int key)
{
    int floor = -1;
    while (root != nullptr)
    {
        if (root->data == key)
        {
            floor = root->data;
            return floor;
        }
        else if (key > root->data)
        {
            floor = root->data;
            root = root->right;
        }
        else
        {
            root = root->left;
        }
    }
    return floor;
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    int key = 13;

    int ceil = findFloor(root, key);

    if (ceil != -1)
    {
        cout << "Floor value for key " << key << " in BST is : " << ceil;
    }
    else
    {
        cout << "Floor value for key " << key << " does NOT exist in BST";
    }

    return 0;
}
