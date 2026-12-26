/*
Problem Description : Given the root of a binary tree, print its Preorder (Root, Left,
Right) and Inorder (Left, Root, Right) traversals using O(1) auxiliary space (without
recursion or an explicit stack).

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Preorder traversal : 1 2 4 5 3 6 7
Inorder traversal  : 4 2 5 1 6 3 7

Note : Uses Morris Traversal (threaded binary tree links) to temporarily create and
remove right-pointer links, leaving the tree structure unchanged afterward (not
thread-safe during traversal). Prints directly to stdout; if root is nullptr, prints
only a newline.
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
Algorithm Used : Morris Inorder Traversal (Threaded Binary Tree)
Intuition : Use a temporary thread connection to return to the current node without a
stack. If curr has no left child, print curr and move right. Otherwise, find the
rightmost node of the left subtree: if its right pointer is null, thread it to curr and
move left; if it already points to curr, remove the thread, print curr, and move to the
right subtree. This prints as Left, Root, Right.

Time Complexity : O(N)
Amortized, where N is the number of nodes in the binary tree (each edge is traversed at
most 3 times across all predecessor searches).

Aux. Space Req. : O(1)
No recursion or extra stack; temporarily modifies and restores tree pointers.

Note : Prints values directly to stdout followed by a newline; prints only a newline if
root is nullptr.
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
Intuition : Use a temporary thread connection to return to the current node without a
stack. If curr has no left child, print curr and move right. Otherwise, find the
rightmost node of the left subtree: if its right pointer is null, print curr, thread it
to curr, and move left; if it already points to curr, remove the thread and move to the
right subtree. This prints as Root, Left, Right.

Time Complexity : O(N)
Amortized, where N is the number of nodes in the binary tree (each edge is traversed at
most 3 times across all predecessor searches).

Aux. Space Req. : O(1)
No recursion or extra stack; temporarily modifies and restores tree pointers.

Note : Prints values directly to stdout followed by a newline; prints only a newline if
root is nullptr.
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
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);

    cout << "Preorder traversal : ";
    preOrder(root);

    cout << "Inorder traversal : ";
    inOrder(root);

    return 0;
}