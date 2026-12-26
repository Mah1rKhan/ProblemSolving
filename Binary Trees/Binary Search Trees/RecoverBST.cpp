/*
Problem Description : Given the root of a Binary Search Tree (BST) where the values
of exactly two nodes have been swapped by mistake, restore the BST in-place without
changing its structure.

for ex.
Tree before recovery :
    3
   / \
  1   4
     /
    2
(inorder : 1 3 2 4; nodes 2 and 3 are swapped)

Tree after recovery :
    2
   / \
  1   4
     /
    3
(inorder : 1 2 3 4)

Note : Modifies the BST in-place by swapping node values. Assumes the original BST had
distinct node values and that two nodes were swapped (either adjacent or non-adjacent
in inorder traversal).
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

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

void inorder(TreeNode *root, vector<int> &ans)
{
    if (root == nullptr)
    {
        return;
    }
    inorder(root->left, ans);
    ans.push_back(root->data);
    inorder(root->right, ans);
}
void recover(TreeNode *root, int &i, vector<int> &inord)
{
    if (root == nullptr || i >= inord.size())
    {
        return;
    }

    recover(root->left, i, inord);

    if (root->data != inord[i])
    {
        root->data = inord[i];
    }
    i++;
    recover(root->right, i, inord);
}
/*
Algorithm Used : Brute Force (Inorder Traversal Storage and Value Repair)
Intuition : This is a brute force solution: get the inorder traversal of the
unrecovered tree and store it in a vector, then find and swap the two out-of-order
values so the vector holds the valid sorted inorder traversal. Traverse the tree
again in order while matching node values against the vector, and overwrite any
mismatching node value with the vector's value.

Time Complexity : O(N)
Where N is the number of nodes in the BST (collects inorder traversal, finds the
swapped pair, and updates mismatched nodes in linear passes).

Aux. Space Req. : O(N)
Stores the inorder vector of size N, plus O(H) recursion stack where H <= N.

Note : Modifies the BST in-place. Assumes exactly two distinct nodes are out of order;
if `root` is nullptr or the tree is already a valid BST (`ind1 == -1` and
`ind2 == -1`), `swap(inord[ind1], inord[ind2])` causes an out-of-bounds access.
*/
void recoverBST1(TreeNode *root)
{
    vector<int> inord;

    inorder(root, inord);

    int ind1 = -1, ind2 = -1;

    for (int i = 1; i < inord.size(); i++)
    {
        if (inord[i] < inord[i - 1])
        {
            if (ind1 == -1)
            {
                ind1 = i - 1;
            }
            ind2 = i;
        }
    }
    swap(inord[ind1], inord[ind2]);
    int ind = 0;
    recover(root, ind, inord);
}

/*
Algorithm Used : Morris Inorder Traversal
Intuition : Use Morris inorder traversal while keeping track of the previous node
(TreeNode *node). Whenever the first violation of increasing order occurs, store the
violating node in `first` (`first = node`), and store the last violation in `second`
(`second = curr`). After full traversal, swap the values of `first` and `second` to
recover a valid BST.

Time Complexity : O(N)
Where N is the number of nodes in the BST (each edge is traversed a constant number of
times).

Aux. Space Req. : O(1)
No recursion or explicit stack; allocates one sentinel TreeNode.

Note : Modifies the BST in-place by temporarily threading right pointers and restoring
them before returning. Safely leaves the tree unchanged if `root` is nullptr or already
a valid BST, though the sentinel `TreeNode(INT_MIN)` (`node`) is not deleted.
*/
void recoverBST2(TreeNode *root)
{
    TreeNode *curr = root;
    TreeNode *node, *first, *second;
    node = new TreeNode(INT_MIN);
    first = nullptr;
    second = nullptr;

    while (curr != nullptr)
    {
        if (curr->left == nullptr)
        {
            // Visit current node
            if (curr->data < node->data)
            {
                if (first == nullptr)
                {
                    first = node;
                }
                second = curr;
            }

            node = curr;
            curr = curr->right;
        }
        else
        {
            TreeNode *prev = curr->left;

            while (prev->right != nullptr && prev->right != curr)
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

                // Visit current node
                if (curr->data < node->data)
                {
                    if (first == nullptr)
                    {
                        first = node;
                    }
                    second = curr;
                }

                node = curr;
                curr = curr->right;
            }
        }
    }

    if (first != nullptr && second != nullptr)
    {
        swap(first->data, second->data);
    }
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 9, 12, 18, 1, 3, 6, 8, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    vector<int> inorder1;
    inorder(root, inorder1);
    cout << "Inorder before recovery : ";
    display(inorder1);

    recoverBST2(root);

    vector<int> inorder2;
    inorder(root, inorder2);
    cout << "Inorder after recovery : ";

    display(inorder2);

    return 0;
}
