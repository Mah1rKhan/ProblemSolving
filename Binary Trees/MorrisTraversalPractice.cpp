/*
Problem Description : Given the root of a binary tree, print its inorder (Left, Root,
Right) and preorder (Root, Left, Right) traversals without using recursion or an
explicit stack (using O(1) auxiliary space).

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Preorder : 1 2 4 5 3 6 7
Inorder  : 4 2 5 1 6 3 7

Note : Both functions print node values directly to stdout separated by spaces followed
by a newline. If the tree is empty (root == nullptr), only a newline is printed.
Morris traversal temporarily creates and removes right-child threads on nodes, leaving
the tree structure unchanged when finished.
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
Algorithm Used : Morris Inorder Traversal (Threaded Binary Tree)
Intuition : Use the thread connection concept to go back to the current root after
finishing its left subtree:
1. Remember the current node (if it has no left child, print it and move right).
2. Otherwise, go to the rightmost node of its left subtree.
3. Connect that rightmost node's right pointer to the current node, then move left.
4. When we reach that rightmost node again via the connection, remove the thread,
   print the current node, and repeat for the right side.
This prints nodes as Left, Root, Right.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each edge is visited a constant
number of times when creating and removing temporary threads).

Aux. Space Req. : O(1)
Uses only constant pointer variables; no recursion or explicit stack.

Note : Prints node values directly to stdout separated by spaces followed by a newline
(prints only a newline if root is nullptr). Temporarily modifies right pointers of
inorder predecessors to thread back to curr and restores them before finishing.
*/

void inOrder(TreeNode *root)
{
    TreeNode *curr = root;
    while (curr != nullptr)
    {
        if (curr->left == nullptr)
        {
            cout << curr->data << ' ';
            curr = curr->right;
        }
        else
        {
            TreeNode *prev = curr->left;

            while (prev->right && prev->right != curr)
            {
                prev = prev->right;
            }

            if (prev->right == nullptr)
            {
                prev->right = curr;
                curr = curr->left;
            }

            else
            {
                prev->right = nullptr;
                cout << curr->data << ' ';
                curr = curr->right;
            }
        }
    }
    cout << endl;
}

/*
Algorithm Used : Morris Preorder Traversal (Threaded Binary Tree)
Intuition : Use the thread connection concept to go back to the current root after
finishing its left subtree:
1. Remember the current node (if it has no left child, print it and move right).
2. Otherwise, go to the rightmost node of its left subtree.
3. If not connected yet, thread that rightmost node to the current node, print the
   current node first, and move to the left subtree.
4. When returning via the connection, remove the thread and repeat for the right side.
This prints nodes as Root, Left, Right.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each edge is visited a constant
number of times when creating and removing temporary threads).

Aux. Space Req. : O(1)
Uses only constant pointer variables; no recursion or explicit stack.

Note : Prints node values directly to stdout separated by spaces followed by a newline
(prints only a newline if root is nullptr). Temporarily modifies right pointers of
inorder predecessors to thread back to curr and restores them before finishing.
*/
void preOrder(TreeNode *root)
{

    TreeNode *curr = root;
    while (curr != nullptr)
    {
        if (curr->left == nullptr)
        {
            cout << curr->data << ' ';
            curr = curr->right;
        }
        else
        {
            TreeNode *prev = curr->left;

            while (prev->right && prev->right != curr)
            {
                prev = prev->right;
            }

            if (prev->right == nullptr)
            {
                prev->right = curr;
                cout << curr->data << ' ';
                curr = curr->left;
            }

            else
            {
                prev->right = nullptr;
                curr = curr->right;
            }
        }
    }
    cout << endl;
}

int main()
{
    vector<int> tree = {1, 2, 3, 4, 5, 6, 7};
    TreeNode *root = buildTree(tree);

    cout << "Preorder traversal : ";
    preOrder(root);

    cout << "Inorder traversal : ";
    inOrder(root);

    return 0;
}