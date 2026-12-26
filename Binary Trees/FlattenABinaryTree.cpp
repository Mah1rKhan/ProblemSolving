/*
Problem Description : Given the root of a binary tree, flatten the tree in-place into
a singly linked list following preorder traversal order, using each node's right
pointer as the next pointer and setting every left pointer to nullptr.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Flattened tree (following right pointers) :
1 2 4 5 3 6 7

Note : Modifies the binary tree in-place; all left child pointers are set to
nullptr. If the tree is empty (root == nullptr), nothing is changed.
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

void display(TreeNode *root)
{
    TreeNode *c = root;
    while (c != nullptr)
    {
        cout << c->data << ' ';
        c = c->right;
    }
    cout << endl;
}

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

void flatten(TreeNode *root, TreeNode *&prev)
{
    if (root == nullptr)
    {
        return;
    }
    flatten(root->right, prev);
    flatten(root->left, prev);
    root->right = prev;
    root->left = nullptr;
    prev = root;
}

/*
Algorithm Used : Reverse Postorder Traversal (Right-Left-Root Recursive DFS)
Intuition : Use reverse postorder traversal (Right, Left, Root). Keep updating the
prev pointer while connecting each node's right pointer to prev and setting its left
pointer to nullptr.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited once).

Aux. Space Req. : O(H)
For the recursion call stack, where H is the height of the tree (O(log N) for
balanced trees, O(N) worst case for skewed trees).

Note : Modifies the tree in-place; does nothing if root is nullptr.
*/
void flattenBinaryTree1(TreeNode *root)
{
    TreeNode *node = root;
    TreeNode *prev = nullptr;
    flatten(node, prev);
}

/*
Algorithm Used : Iterative Preorder Traversal using Explicit Stack
Intuition : Use a manually created stack to simulate flattening iteratively. Push the
right child then the left child so the left node stays on top, connect the current
node's right pointer to the stack top, set left to nullptr, and repeat for all
subtrees.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is pushed and popped
once).

Aux. Space Req. : O(N)
In the worst case (O(H) for the explicit stack, up to O(N) for a skewed tree).

Note : Modifies the tree in-place; returns early if root is nullptr.
*/
void flattenBinaryTree2(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    stack<TreeNode *> st;
    st.push(root);

    while (!st.empty())
    {
        TreeNode *currNode = st.top();
        st.pop();

        if (currNode->right)
        {
            st.push(currNode->right);
        }
        if (currNode->left)
        {
            st.push(currNode->left);
        }

        if (!st.empty())
        {
            currNode->right = st.top();
        }
        currNode->left = nullptr;
    }
}

/*
Algorithm Used : Morris Traversal (Iterative Pointer Rewiring)
Intuition : Traverse from root using currNode. Whenever currNode has a left child,
find the rightmost node in its left subtree, link that node's right pointer to
currNode->right, move currNode->left to currNode->right, set currNode->left to
nullptr, and advance to currNode->right.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is visited at most
twice).

Aux. Space Req. : O(1)

Note : Modifies the tree in-place using no recursion or extra stack; does nothing if
root is nullptr.
*/
void flattenBinaryTree3(TreeNode *root)
{
    TreeNode *currNode = root;
    while (currNode != nullptr)
    {
        if (currNode->left != nullptr)
        {
            TreeNode *prev = currNode->left;

            while (prev->right)
            {
                prev = prev->right;
            }
            prev->right = currNode->right;
            currNode->right = currNode->left;
            currNode->left = nullptr;
        }
        currNode = currNode->right;
    }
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

    preOrder(root);

    flattenBinaryTree3(root);

    display(root);

    return 0;
}