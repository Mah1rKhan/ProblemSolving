/*
Problem Description : Given the root of a Binary Search Tree (BST) and an integer
value, delete the node with that value from the BST (if it exists) and return the root
of the resulting valid BST.

for ex.
BST:
        10
       /  \
      5    15
     / \   / \
    2   8 12 18
value = 5

Resulting BST (e.g., via deleteNode2):
        10
       /  \
      8    15
     /    /  \
    2    12  18

Note : Modifies the tree in-place. Multiple valid BST structures are possible after
deletion (deleteNode1 promotes the left child; deleteNode2 promotes the right child).
Both implementations assume a non-empty BST (root != nullptr) and distinct node
values; if value is not found, the tree remains unchanged.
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

TreeNode *findRight(TreeNode *root)
{
    while (root->right != nullptr)
    {
        root = root->right;
    }
    return root;
}

TreeNode *helper(TreeNode *root)
{
    if (root->left == nullptr)
    {
        return root->right;
    }
    if (root->right == nullptr)
    {
        return root->left;
    }

    TreeNode *rightChild = root->right;
    TreeNode *lastRight = findRight(root->left);
    lastRight->right = rightChild;
    TreeNode *temp = root->left;
    delete root;
    return temp;
}

/*
Algorithm Used : Iterative BST Search with Left-Subtree Promotion
Intuition : Use binary search to find the parent node of the target node (or handle
root directly), attach the left side of the target node to the parent node, and attach
the right side of the target node to the rightmost node of the left subtree. In this
way the target node can be deleted while still maintaining the property of the BST.

Time Complexity : O(H)
Where H is the height of the BST (O(log N) for a balanced BST, O(N) worst case for a
skewed BST, where N is the number of nodes).

Aux. Space Req. : O(1)

Note : Modifies the BST in-place by attaching the deleted node's right subtree to the
rightmost node of its left subtree. Does not check if root == nullptr (empty tree
causes a null pointer dereference). In helper, deleting a node with a null left or
right child does not call delete on the removed node.
*/
TreeNode *deleteNode1(TreeNode *root, int value)
{
    if (root->data == value)
    {
        return helper(root);
    }

    TreeNode *curr = root;

    while (curr != nullptr)
    {
        if (value < curr->data)
        {
            if (curr->left && curr->left->data == value)
            {
                curr->left = helper(curr->left);
                break;
            }
            else
            {
                curr = curr->left;
            }
        }

        else
        {
            if (curr->right && curr->right->data == value)
            {
                curr->right = helper(curr->right);
                break;
            }
            else
            {
                curr = curr->right;
            }
        }
    }
    return root;
}

TreeNode *findLeft(TreeNode *root)
{
    while (root->left != nullptr)
    {
        root = root->left;
    }
    return root;
}

TreeNode *helper2(TreeNode *root)
{
    if (root->left == nullptr)
    {
        TreeNode *temp = root->right;
        delete root;
        return temp;
    }
    if (root->right == nullptr)
    {
        TreeNode *temp = root->left;
        delete root;
        return temp;
    }

    TreeNode *leftChild = root->left;
    TreeNode *lastLeft = findLeft(root->right);
    lastLeft->left = leftChild;
    TreeNode *temp = root->right;
    delete root;
    return temp;
}

/*
Algorithm Used : Iterative BST Search with Right-Subtree Promotion
Intuition : Use binary search to find the parent node of the target node (or handle
root directly), attach the right side of the target node to the parent node, and
attach the left side of the target node to the leftmost node of the right subtree.
In this way the target node can be deleted while still maintaining the BST property.

Time Complexity : O(H)
Where H is the height of the BST (O(log N) for a balanced BST, O(N) worst case for a
skewed BST, where N is the number of nodes).

Aux. Space Req. : O(1)

Note : Modifies the BST in-place by attaching the deleted node's left subtree to the
leftmost node of its right subtree (and frees the deleted node in all cases). Does not
check if root == nullptr (empty tree causes a null pointer dereference).
*/
TreeNode *deleteNode2(TreeNode *root, int value)
{
    if (root->data == value)
    {
        return helper2(root);
    }

    TreeNode *curr = root;
    while (curr != nullptr)
    {
        if (value < curr->data)
        {
            if (curr->left && curr->left->data == value)
            {
                curr->left = helper2(curr->left);
                break;
            }
            else
            {
                curr = curr->left;
            }
        }

        else
        {
            if (curr->right && curr->right->data == value)
            {
                curr->right = helper2(curr->right);
                break;
            }
            else
            {
                curr = curr->right;
            }
        }
    }
    return root;
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

    // vector<int> tree = {10, 5, 12, 2, 8, 11, 14, -1, -1, -1, -1, -1, -1, -1, -1};

    TreeNode *root = buildTree(tree);

    cout << "Tree before deletion : " << endl;
    levelOrderTraversal(root);

    int value = 5;

    root = deleteNode2(root, value);

    cout << "Tree after deletion : " << endl;
    levelOrderTraversal(root);

    return 0;
}
