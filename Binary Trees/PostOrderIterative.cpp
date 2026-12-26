/*
Problem Description : Given the root of a binary tree, print its postorder traversal
(Left, Right, Root) iteratively without using recursion.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

4 5 2 6 7 3 1

Note : Prints the node values directly to stdout separated by spaces
(traversePostOrder1 also prints a trailing newline, whereas traversePostOrder2 does
not). If the tree is empty (root == nullptr), nothing is printed.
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
Algorithm Used : Iterative Depth First Search (Two Explicit Stacks)
Intuition : Use two stacks: the first stack explores nodes and pushes left then right
children onto it, while the second stack stores the traversed nodes in reverse
postorder (Root, Right, Left) so popping it prints Left, Right, Root.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is pushed and popped once
per stack).

Aux. Space Req. : O(N)
For the two explicit stacks (the second stack stores all N nodes before printing).

Note : Prints directly to stdout with a trailing newline; returns early without
printing if root is nullptr.
*/

void traversePostOrder1(TreeNode *root)
{
    // Left , Right , Root
    if (root == nullptr)
    {
        return;
    }
    stack<TreeNode *> st1;
    stack<TreeNode *> st2;
    TreeNode *node = root;
    st1.push(node);

    while (!st1.empty())
    {
        node = st1.top(); // current left most node
        st1.pop();
        st2.push(node);

        if (node->left)
        {
            st1.push(node->left);
        }
        if (node->right)
        {
            st1.push(node->right);
        }
    }

    while (!st2.empty())
    {
        node = st2.top();
        st2.pop();
        cout << node->data << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Iterative Depth First Search (Single Explicit Stack)
Intuition : Use one stack and keep pushing nodes while moving as far left as
possible. When there is no left child, check the top node's right child: if it
exists, move to that right subtree; if it is null, pop and print the top node (and
keep popping parent nodes as long as we just finished their right child).

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is pushed onto and popped
from the stack once).

Aux. Space Req. : O(H)
For the explicit stack, where H is the height of the tree (O(log N) for balanced trees,
O(N) worst case for skewed trees).

Note : Prints directly to stdout without a trailing newline; returns early without
printing if root is nullptr.
*/
void traversePostOrder2(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    stack<TreeNode *> st;
    TreeNode *curr = root;
    while (curr != nullptr || !st.empty())
    {
        if (curr != nullptr)
        {
            st.push(curr);
            curr = curr->left;
        }

        else
        {
            TreeNode *temp = st.top()->right;

            if (temp == nullptr)
            {
                temp = st.top();
                st.pop();
                cout << temp->data << ' ';

                while (!st.empty() && temp == st.top()->right)
                {
                    temp = st.top();
                    st.pop();
                    cout << temp->data << ' ';
                }
            }
            else
            {
                curr = temp;
            }
        }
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

    cout << "Post Order  : "; // 4 5 2 6 7 3 1
    traversePostOrder2(root);

    return 0;
}