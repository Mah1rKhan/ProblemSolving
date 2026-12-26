/*
Problem Description : Given the root of a Binary Search Tree (BST) and a 1-based
integer k, find and return the kth smallest element in the BST. Return -1 if k is out
of range.

for ex.
BST:
        10
       /  \
      5    15
     / \   / \
    2   8 12 18
k = 3

3rd smallest element = 8 (sorted order: 2, 5, 8, 10, 12, 15, 18)

Note : k is 1-based (k = 1 is the smallest element). Returns -1 if the tree is empty,
k <= 0, or k > N (number of nodes). Uses -1 as the "not found" sentinel, so a node
value of -1 cannot be distinguished from an invalid k (and prevents early exit in
kthSmallestElement1).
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

void kthSmallest(TreeNode *root, int &k, int &ans)
{
    if (root == nullptr || ans != -1)
    {
        return;
    }
    kthSmallest(root->left, k, ans);
    if (--k == 0)
    {
        ans = root->data;
        return;
    }
    kthSmallest(root->right, k, ans);
}

/*
Algorithm Used : Recursive Inorder Traversal
Intuition : Use inorder traversal to traverse elements in sorted order (in a BST,
left < root < right, so left-root-right traversal yields sorted values). Decrement k
for each node visited; when k becomes zero, we reach the kth smallest node in the BST.

Time Complexity : O(H + k)
When 1 <= k <= N and the kth value is not -1 (O(N) in the worst case), where N is the
number of nodes and H is the height of the BST.

Aux. Space Req. : O(H)
Where H is the height of the BST (O(log N) for a balanced BST, O(N) worst case for a
skewed BST) for the recursion call stack.

Note : Uses 1-based k. Returns -1 if root == nullptr, k <= 0, or k > N. Uses ans != -1
as the early-exit condition in kthSmallest, so if the kth smallest node has value -1
it continues traversing the remaining nodes and returns -1 (indistinguishable from
"not found").
*/
int kthSmallestElement1(TreeNode *root, int k)
{
    int ans = -1, count = 0;
    kthSmallest(root, k, ans);
    return ans;
}

void inOrder(TreeNode *root, int k, int &ans)
{
    TreeNode *curr = root;

    while (curr != nullptr)
    {
        if (curr->left == nullptr)
        {
            if (--k == 0)
            {
                ans = curr->data;
            }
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
                if (--k == 0)
                {
                    ans = curr->data;
                }
                curr = curr->right;
            }
        }
    }
}

/*
Algorithm Used : Morris Inorder Traversal
Intuition : Do the same as above (traverse in sorted inorder and decrement k at each
node), but use Morris traversal to avoid auxiliary recursion stack space.

Time Complexity : O(N)
Where N is the number of nodes in the BST (traverses all nodes to restore all
temporary threaded pointers).

Aux. Space Req. : O(1)

Note : Uses 1-based k. Temporarily threads right pointers of inorder predecessors during
traversal and restores them before returning. Returns -1 if root == nullptr, k <= 0, or
k > N. Assumes -1 is not needed to distinguish a valid node value from "not found".
*/
int kthSmallestElement2(TreeNode *root, int k)
{
    int ans = -1;
    inOrder(root, k, ans);
    return ans;
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    int k = 15;

    int kthElement = kthSmallestElement2(root, k);

    if (kthElement != -1)
    {
        cout << k << "th smallest Element in BST : " << kthElement;
    }
    else
    {
        cout << k << "th smallest element does not exist, as k > N";
    }
    cout << endl;

    return 0;
}
