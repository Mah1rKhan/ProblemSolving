/*
Problem Description : Given the root of a Binary Search Tree (BST) and an integer
value, insert a new node with that value into the BST such that the resulting tree
remains a valid BST, and return the root.

for ex.
BST:
        10
       /  \
      5    15
     / \   / \
    2   8 12 18
value = 17

Resulting BST:
        10
       /  \
      5    15
     / \   / \
    2   8 12 18
             /
            17

Note : Modifies the BST in-place and always inserts the new node at a leaf position
without rebalancing. Handles an empty tree (root == nullptr) by returning a new
single-node BST. Duplicate values (>= curr->data) are inserted into the right subtree.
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

// This for building large trees automatically using vector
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
// Just for output and debugging
void levelOrderTraversal(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }

    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty())
    {
        int size = q.size();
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
            cout << currRoot->data << ' ';
        }
        cout << endl;
    }
    cout << endl;
}

/*
Algorithm Used : Iterative Binary Search on BST
Intuition : If the tree is already a valid BST, the new node can be easily inserted at
its appropriate leaf node position. Use iterative binary search to find its valid
parent position, and insert the node to its left or right as per its value. This
algorithm is simple and intuitive to implement, though inserting at a leaf increases the
height of the tree.

Time Complexity : O(H)
Where H is the height of the BST (O(log N) for a balanced BST, O(N) worst case for a
skewed BST, where N is the number of nodes).

Aux. Space Req. : O(1)
Excluding the newly allocated TreeNode.

Note : Modifies the BST in-place by inserting the new node as a leaf without
rebalancing. Handles root == nullptr by returning a new single-node BST. Duplicate
values (>= curr->data) are inserted into the right subtree.
*/
TreeNode *insertInBST(TreeNode *root, int value)
{
    if (root == nullptr)
    {
        return new TreeNode(value);
    }
    TreeNode *curr = root;

    while (true)
    {
        if (value >= curr->data)
        {
            if (curr->right)
            {
                curr = curr->right;
            }
            else
            {
                curr->right = new TreeNode(value);
                break;
            }
        }

        else
        {
            if (curr->left)
            {
                curr = curr->left;
            }
            else
            {
                curr->left = new TreeNode(value);
                break;
            }
        }
    }
    return root;
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    cout << "Tree before insertion : " << endl;
    levelOrderTraversal(root);

    int key = 17;
    cout << "Tree after insertion : " << endl;
    root = insertInBST(root, key);

    levelOrderTraversal(root);

    return 0;
}
