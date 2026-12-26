/*
Problem Description : Given the postorder and inorder traversals of a binary tree,
construct and return the unique binary tree that produces those traversals.

for ex.
Inorder   : 4 2 5 1 6 3 7
Postorder : 4 5 2 6 7 3 1

Constructed Binary Tree :
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Note : Assumes all node values in the tree are unique (duplicate values cannot
uniquely determine subtree boundaries) and that both traversals represent the same
valid binary tree. Returns nullptr if the traversals have different sizes or are
empty.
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

void display(vector<int> &traversal)
{
    for (auto x : traversal)
    {
        cout << x << ' ';
    }
    cout << endl;
}

// 1. Left subtree
// 2. Root node
// 3. Right subtree
void traverseInorder(TreeNode *root, vector<int> &traversal)
{
    if (root != nullptr)
    {
        traverseInorder(root->left, traversal);
        // cout << root->data << ' ';
        traversal.push_back(root->data);
        traverseInorder(root->right, traversal);
    }
}

vector<int> inOrder(TreeNode *root)
{
    vector<int> traversal;
    traverseInorder(root, traversal);
    return traversal;
}

// 1. Root node
// 2. Left subtree
// 3. Right subtree

void traversePreorder(TreeNode *root, vector<int> &traversal)
{
    if (root != nullptr)
    {
        // cout << root->data << ' ';
        traversal.push_back(root->data);
        traversePreorder(root->left, traversal);
        traversePreorder(root->right, traversal);
    }
}

vector<int> preOrder(TreeNode *root)
{
    vector<int> traversal;
    traversePreorder(root, traversal);
    return traversal;
}
// 1. Left subtree
// 2. Right subtree
// 3. Root node

void traversePostorder(TreeNode *root, vector<int> &traversal)
{
    if (root != nullptr)
    {
        traversePostorder(root->left, traversal);
        traversePostorder(root->right, traversal);
        // cout << root->data << ' ';
        traversal.push_back(root->data);
    }
}

vector<int> postOrder(TreeNode *root)
{
    vector<int> traversal;
    traversePostorder(root, traversal);
    return traversal;
}

TreeNode *buildTree(vector<int> &postOrder, int postStart, int postEnd, vector<int> &inOrder,
                int inStart, int inEnd, map<int, int> &inMap)
{
    if (postStart > postEnd || inStart > inEnd)
    {
        return nullptr;
    }

    TreeNode *root = new TreeNode(postOrder[postEnd]);
    int inRoot = inMap[postOrder[postEnd]];
    int numsLeft = inRoot - inStart;

    root->left = buildTree(postOrder, postStart, postStart + numsLeft - 1, inOrder, inStart,
                           inRoot - 1, inMap);
    root->right = buildTree(postOrder, postStart + numsLeft, postEnd - 1, inOrder, inRoot + 1, inEnd, inMap);

    return root;
}

/*
Algorithm Used : Recursive Divide and Conquer using Ordered Map (std::map)
Intuition : Use the concept that postorder always ends with the root for any
tree/subtree, and inorder always has the root in the middle with left subtree
elements on the left and right subtree elements on the right. Combining this
information with a map of inorder indices, recursively build the tree.

Time Complexity : O(N log N)
Where N is the number of nodes (O(N log N) to build std::map and O(log N) per lookup
across N recursive node constructions).

Aux. Space Req. : O(N)
O(N) for inMap storing inorder indices, plus O(H) for the recursion call stack
where H is the tree height, up to O(N).

Note : Returns nullptr if postOrder and inOrder have different sizes or are empty.
Assumes both traversals contain the same unique values (duplicate values overwrite
earlier indices in inMap).
*/
TreeNode *getTree(vector<int> &postOrder, vector<int> &inOrder)
{

    if (postOrder.size() != inOrder.size())
    {
        return nullptr;
    }

    map<int, int> inMap;

    for (int i = 0; i < inOrder.size(); i++)
    {
        inMap[inOrder[i]] = i;
    }
    TreeNode *root = buildTree(postOrder, 0, postOrder.size() - 1, inOrder, 0, inOrder.size() - 1, inMap);
    return root;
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

    vector<int> in = inOrder(root);
    cout << "In order : ";
    display(in);

    vector<int> pre = preOrder(root);
    cout << "Pre order : ";
    display(pre);

    vector<int> post = postOrder(root);
    cout << "Post order : ";
    display(post);

    root = getTree(post, in);

    vector<int> in2 = inOrder(root);
    cout << "New In order : ";
    display(in2);

    vector<int> pre2 = preOrder(root);
    cout << "New Pre order : ";
    display(pre2);

    vector<int> post2 = postOrder(root);
    cout << "New Post order : ";
    display(post2);

    return 0;
}