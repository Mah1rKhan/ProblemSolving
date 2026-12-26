/*
Problem Description : Given the preorder traversal of a Binary Search Tree (BST) as an
array, reconstruct and return the root of the original BST.

for ex.
preOrder = [10, 5, 2, 1, 3, 8, 6, 9, 15, 12, 11, 14, 18, 16, 20]

BST rooted at 10 with preorder traversal: 10 5 2 1 3 8 6 9 15 12 11 14 18 16 20

Note : Assumes preOrder is a valid preorder traversal of a BST with distinct integer
values (required by constructBST2; duplicate values are handled inconsistently across
the three approaches). constructBST1 fails on an empty input array, whereas
constructBST2 and constructBST3 return nullptr.
*/

#include <iostream>
#include <map>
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

vector<int> preOrder(TreeNode *root)
{
    vector<int> ans;
    TreeNode *curr = root;
    while (curr != nullptr)
    {
        if (curr->left == nullptr)
        {
            // cout << curr->data << ' ';
            ans.push_back(curr->data);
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
                // cout << curr->data << ' ';
                ans.push_back(curr->data);
                curr = curr->left;
            }
            else
            {
                prev->right = nullptr;
                curr = curr->right;
            }
        }
    }
    // cout << endl;
    return ans;
}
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

/*
Algorithm Used : Brute Force (Repeated Iterative BST Insertion)
Intuition : This is an extreme brute force solution: create the tree from the ground
up and insert every node into its correct BST position.

Time Complexity : O(N^2)
In the worst case for a skewed BST (O(N * H), where N is the number of nodes and H is
the height of the BST; O(N log N) on average if balanced).

Aux. Space Req. : O(1)
Excluding the output tree nodes.

Note : Fails (out-of-bounds access on preOrder[0]) if preOrder is empty. Inserts
duplicate values into the right subtree.
*/
TreeNode *constructBST1(vector<int> &preOrder)
{
    TreeNode *root = new TreeNode(preOrder[0]);

    for (int i = 1; i < preOrder.size(); i++)
    {
        root = insertInBST(root, preOrder[i]);
    }
    return root;
}

TreeNode *construct(vector<int> &preOrder, int preStart, int preEnd, vector<int> &inOrder,
                int inStart, int inEnd, map<int, int> &inMap)
{
    if (preStart > preEnd || inStart > inEnd)
    {
        return nullptr;
    }

    TreeNode *root = new TreeNode(preOrder[preStart]);
    int inRoot = inMap[root->data];
    int numsLeft = inRoot - inStart;

    root->left = construct(preOrder, preStart + 1, preStart + numsLeft, inOrder, inStart, inRoot - 1, inMap);
    root->right = construct(preOrder, preStart + numsLeft + 1, preEnd, inOrder, inRoot + 1, inEnd, inMap);

    return root;
}
/*
Algorithm Used : Sorting + Tree Reconstruction from Preorder and Inorder Traversals
Intuition : Get the inorder traversal by sorting the preorder traversal, then
construct the unique binary tree using the preorder and inorder traversals combined.

Time Complexity : O(N log N)
Where N is the number of nodes (sorting inorder and std::map insertions/lookups).

Aux. Space Req. : O(N)
For the inorder array, inMap std::map, and O(H) recursion stack where H is tree
height (excluding the output tree nodes).

Note : Requires all values in preOrder to be distinct because inMap maps each value
to a single inorder index. Returns nullptr for an empty input.
*/
TreeNode *constructBST2(vector<int> &preOrder)
{
    vector<int> inOrder(preOrder.begin(), preOrder.end());
    sort(inOrder.begin(), inOrder.end());

    map<int, int> inMap;

    for (int i = 0; i < inOrder.size(); i++)
    {
        inMap[inOrder[i]] = i;
    }
    TreeNode *root = construct(preOrder, 0, preOrder.size() - 1, inOrder, 0, inOrder.size() - 1, inMap);
    return root;
}


TreeNode *build(vector<int> &preOrder, int &i, int bound)
{
    if (i == preOrder.size() || preOrder[i] > bound)
    {
        return nullptr;
    }
    TreeNode *root = new TreeNode(preOrder[i++]);
    root->left = build(preOrder, i, root->data);
    root->right = build(preOrder, i, bound);
    return root;
}
/*
Algorithm Used : Recursive Upper-Bound Traversal
Intuition : Use the range concept from validate BST: insert elements recursively into
the left subtree using currNode->data as the upper bound, and into the right subtree
using the parent's upper bound condition, then backtrack to the root node.

Time Complexity : O(N)
Where N is the number of nodes in preOrder.

Aux. Space Req. : O(H)
For the recursion stack, where H is the height of the BST (O(N) in the worst case
for a skewed tree; excluding the output tree nodes).

Note : Returns nullptr for an empty input. Assumes distinct values for a strict BST
(equal values would be placed in the left subtree).
*/
TreeNode *constructBST3(vector<int> &preOrder)
{
    int i = 0;
    return build(preOrder, i, INT_MAX);
}
int main()
{

    vector<int> tree = {10, 5, 15, 2, 8, 12, 18, 1, 3, 6, 9, 11, 14, 16, 20,
                        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    TreeNode *root = buildTree(tree);

    vector<int> pre = preOrder(root);

    cout << "Pre order traversal : ";
    display(pre);

    TreeNode *root2 = constructBST3(pre);
    vector<int> pre2 = preOrder(root2);

    cout << "New tree pre order traversal : ";
    display(pre2);

    return 0;
}
