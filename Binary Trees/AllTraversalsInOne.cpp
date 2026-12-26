/*
Problem Description : Given the root of a binary tree, compute and print its Preorder,
Inorder, and Postorder traversals in a single traversal pass.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Pre Order  : 1 2 4 5 3 6 7
In Order   : 4 2 5 1 6 3 7
Post Order : 4 5 2 6 7 3 1

Note : If the tree is empty (root == nullptr), nothing is printed.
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

/*
Algorithm Used : Iterative Depth First Search (Single-Stack State Machine)
Intuition : Use a stack storing each node with a visit state (1, 2, or 3). Start by
pushing (root, 1). In state 1, record the node in preorder, increment state to 2,
push it back, and push its left child with state 1. In state 2, record it in inorder,
increment state to 3, push it back, and push its right child with state 1. In state 3,
record it in postorder without pushing it back.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (each node is processed 3 times).

Aux. Space Req. : O(N)
O(H) for the explicit stack where H is the tree height, plus O(N) to store the three
traversal lists.

Note : Returns early without printing if root is nullptr.
*/
void allTraversals(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }

    stack<pair<TreeNode *, int>> st;
    vector<int> preOrder, inOrder, postOrder;
    st.push({root, 1});

    while (!st.empty())
    {
        auto it = st.top();
        st.pop();

        // this is part for pre order
        // increment 1 to 2
        // push the left side of the tree

        if (it.second == 1)
        {
            preOrder.push_back(it.first->data);
            it.second++;
            st.push(it);
            if (it.first->left != nullptr)
            {
                st.push({it.first->left, 1});
            }
        }

        // this part is for in order
        // increment 2 to 3
        // push right side of the tree
        else if (it.second == 2)
        {
            inOrder.push_back(it.first->data);
            it.second++;
            st.push(it);
            if (it.first->right != nullptr)
            {
                st.push({it.first->right, 1});
            }
        }

        // dont push it back again
        else
        {
            postOrder.push_back(it.first->data);
        }
    }

    cout << "Pre Order  : ";
    display(preOrder);

    cout << "In Order   : ";
    display(inOrder);

    cout << "Post Order : ";
    display(postOrder);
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

    allTraversals(root);

    return 0;
}