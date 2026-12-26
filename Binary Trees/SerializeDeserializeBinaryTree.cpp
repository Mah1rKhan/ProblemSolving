/*
Problem Description : Design functions to serialize a binary tree into a vector of
integers (using level-order traversal with -1 as a marker for null pointers) and
deserialize that vector back into the original binary tree.

for ex.
        1
       / \
      2   3
     / \ / \
    4  5 6  7

Serialized   : 1 2 3 4 5 6 7 -1 -1 -1 -1 -1 -1 -1 -1
Deserialized : reconstructs the identical tree (Inorder : 4 2 5 1 6 3 7)

Note : Uses -1 as a sentinel value to represent nullptr, so tree node values must not be
-1. An empty tree serializes to an empty vector and deserializes back to nullptr.
deSerialize assumes any non-empty input vector is valid output from serialize.
*/
#include <iostream>
#include <string>
#include <sstream>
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
Algorithm Used : Breadth First Search (Level Order Traversal using Queue)
Intuition : Use level order traversal using a queue; if a popped node (left or right
child) is nullptr, insert -1 into the vector, otherwise insert the node's data and
enqueue its left and right children in level-order form.

Time Complexity : O(N)
Where N is the number of nodes in the binary tree (processes N non-null nodes and N + 1
null placeholders).

Aux. Space Req. : O(N)
For the BFS queue (up to O(W) nodes plus leaves' null children, O(N) worst case),
excluding the returned serialized vector of size 2N + 1.

Note : Encodes nullptr children as -1, so node values cannot equal -1. Returns an empty
vector if root is nullptr.
*/

vector<int> serialize(TreeNode *root)
{
    vector<int> ans;
    if (root == nullptr)
    {
        return ans;
    }
    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty())
    {
        TreeNode *currNode = q.front();
        q.pop();
        if (currNode == nullptr)
        {
            ans.push_back(-1);
        }
        else
        {
            ans.push_back(currNode->data);
            q.push(currNode->left);
            q.push(currNode->right);
        }
    }
    return ans;
}

/*
Algorithm Used : Breadth First Search (Level Order Reconstruction using Queue)
Intuition : Use the same level order traversal to rebuild the tree: first create the
root node from data[0] and push it to the queue. For each popped node, the next two
elements in the vector are its left and right child values (if not -1, create the child
node and push it to the queue), iteratively building the tree top to bottom level-wise.

Time Complexity : O(N)
Where N is the number of nodes in the reconstructed binary tree (linear scan over the
2N + 1 entries in data).

Aux. Space Req. : O(W)
For the BFS queue, where W is the maximum width of the tree (O(N) worst case),
excluding the newly allocated tree nodes.

Note : Returns nullptr if data is empty. Assumes data is a valid level-order encoding
produced by serialize (with -1 representing nullptr and data[0] != -1 when non-empty).
*/

TreeNode *deSerialize(vector<int> &data)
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

void printInOrder(TreeNode *root)
{
    if (root == nullptr)
    {
        return;
    }
    printInOrder(root->left);
    cout << root->data << ' ';
    printInOrder(root->right);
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

    cout << "Tree before serialization : ";
    printInOrder(root);
    cout << endl;

    vector<int> s = serialize(root);
    cout << "Serialized string : ";
    display(s);

    TreeNode *root2 = deSerialize(s);
    cout << "Tree after deserialization : ";
    printInOrder(root2);

    return 0;
}