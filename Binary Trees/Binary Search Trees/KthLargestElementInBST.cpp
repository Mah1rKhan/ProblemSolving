/*
Problem Description : Given the root of a Binary Search Tree (BST) and a 1-based
integer k, find and return the kth largest element in the BST. Return -1 if k is out of
range.

for ex.
BST:
        10
       /  \
      5    15
     / \   / \
    2   8 12 18
k = 2

2nd largest element = 15 (sorted order: 2, 5, 8, 10, 12, 15, 18)

Note : k is 1-based (k = 1 is the largest element). Returns -1 if the tree is empty,
k <= 0, or k > N (number of nodes). Uses -1 as the "not found" sentinel, so a node
value of -1 cannot be distinguished from an invalid k.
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

int countNodes1(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }
    return 1 + countNodes1(root->left) + countNodes1(root->right);
}

/*
Algorithm Used : Recursive Node Count + Recursive Inorder Traversal
Intuition : Count the number of nodes n present in the BST, so the kth largest element
equals the (n - k + 1)th smallest element. Since left < root < right in a BST, inorder
traversal (left, root, right) visits nodes in sorted order. Traverse inorder and
decrement the target count at each node; when it reaches zero, we have found the kth
largest node.

Time Complexity : O(N)
Where N is the number of nodes in the BST (countNodes1 visits all N nodes, and
kthSmallest visits up to N - k + 1 nodes).

Aux. Space Req. : O(H)
Where H is the height of the BST (O(log N) for a balanced BST, O(N) worst case for a
skewed BST) for the recursion call stack.

Note : Uses 1-based k. Returns -1 if root == nullptr, k <= 0, or k > N. Uses -1 as the
"not found" sentinel (and early-stop check ans != -1 in kthSmallest).
*/
int kthLargestElement1(TreeNode *root, int k)
{
    int ans = -1, count = 0;
    int n = countNodes1(root);
    k = n - k + 1;
    kthSmallest(root, k, ans);
    return ans;
}

int countNodes2(TreeNode *root)
{
    int count = 0;
    TreeNode *curr = root;
    while (curr != nullptr)
    {
        if (curr->left == nullptr)
        {
            count++;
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
                count++;
                curr = curr->right;
            }
        }
    }
    return count;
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
Algorithm Used : Morris Traversal (Node Count + Inorder Traversal)
Intuition : Do the same as above (count nodes and find the (n - k + 1)th smallest
element via inorder traversal), but use Morris traversal to avoid auxiliary stack
space.

Time Complexity : O(N)
Where N is the number of nodes in the BST (countNodes2 and inOrder each perform a full
Morris traversal).

Aux. Space Req. : O(1)

Note : Uses 1-based k. Temporarily threads right pointers of inorder predecessors during
traversal and restores them before returning. Returns -1 if root == nullptr, k <= 0, or
k > N. Assumes -1 is not needed to distinguish a valid node value from "not found".
*/
int kthLargestElement2(TreeNode *root, int k)
{
    int ans = -1;
    int n = countNodes2(root);
    if (k > n)
    {
        return ans;
    }
    k = n - k + 1;
    inOrder(root, k, ans);
    return ans;
}

int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    int k = 16;

    int kthElement = kthLargestElement2(root, k);

    if (kthElement != -1)
    {
        cout << k << "th Largest Element in BST : " << kthElement;
    }
    else
    {
        cout << k << "th Largest element does not exist, as k > N";
    }
    cout << endl;

    return 0;
}
