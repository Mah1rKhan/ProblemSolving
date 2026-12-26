/*
Problem Description : Given the head of a singly linked list and an integer K,
reverse the nodes of the list in groups of size K and return the head of the modified
list. If the remaining nodes at the end form a group smaller than K, leave them in
their original order.

for ex.
List : 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> NULL, K = 3

Modified List : 3 -> 2 -> 1 -> 6 -> 5 -> 4 -> 7 -> 8 -> NULL

Note : Modifies the linked list in-place by re-linking node pointers. If the list is
empty, has a single node, or K == 1, returns head unchanged. Assumes K >= 1 (if K <= 0,
returns head unchanged).
*/

#include <iostream>
using namespace std;

class ListNode
{
public:
    int data;
    ListNode *next;

    ListNode(int data, ListNode *next)
    {
        this->data = data;
        this->next = next;
    }

    ListNode(int data)
    {
        this->data = data;
        this->next = nullptr;
    }
};

void display(ListNode *head)
{
    ListNode *c = head;
    while (c)
    {
        cout << c->data << ' ';
        c = c->next;
    }
    cout << endl;
}

ListNode *arrayToLL(vector<int> &arr)
{
    if (arr.empty())
        return nullptr;

    ListNode *head = new ListNode(arr[0]);
    ListNode *c = head;

    for (int i = 1; i < arr.size(); i++)
    {
        ListNode *temp = new ListNode(arr[i]);
        c->next = temp;
        c = c->next;
    }
    return head;
}

ListNode *reverseLL(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }
    ListNode *last = nullptr;
    ListNode *c = head;

    while (c != nullptr)
    {
        ListNode *nextNode = c->next;
        c->next = last;
        last = c;
        c = nextNode;
    }
    return last;
}

ListNode *getKthNode(ListNode *head, int k)
{
    if (k == 1 || head == nullptr || head->next == nullptr)
    {
        return head;
    }

    int count = 1;
    ListNode *c = head;
    while (c != nullptr && count != k)
    {
        c = c->next;
        count++;
    }
    return c;
}

/*
Algorithm Used : Iterative K-Group Reversal (In-Place Pointer Manipulation)
Intuition : Follow these steps for each group while storing appropriate pointers for
modified connections:
1. Get the kth node (if null, attach remaining nodes to prevNode and stop).
2. Save nextNode and set kthNode->next = nullptr.
3. Reverse from currNode to kthNode and link the reversed group back into the list.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (each node is visited at most twice:
once to locate the Kth node and once during group reversal).

Aux. Space Req. : O(1)

Note : Reverses each complete group of size K in-place by updating next pointers and
leaves any trailing group of fewer than K nodes unchanged. Returns head unchanged when
k == 1, k <= 0, or the list has fewer than 2 nodes.
*/

ListNode *reverseNodesInKGroups(ListNode *head, int k)
{
    if (k == 1 || head == nullptr || head->next == nullptr)
    {
        return head;
    }
    ListNode *currNode = head;
    ListNode *prevNode = nullptr;

    while (currNode != nullptr)
    {
        ListNode *kthNode = getKthNode(currNode, k);

        if (kthNode == nullptr)
        {
            if (prevNode)
            {
                prevNode->next = currNode;
            }
            break;
        }

        ListNode *nextNode = kthNode->next;
        kthNode->next = nullptr;

        reverseLL(currNode);

        if (currNode == head)
        {
            head = kthNode;
        }
        else
        {
            prevNode->next = kthNode;
        }

        prevNode = currNode;
        currNode = nextNode;
    }
    return head;
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8};
    ListNode *head = arrayToLL(arr);
    display(head);

    int k = 3;

    head = reverseNodesInKGroups(head, k);

    display(head);

    return 0;
}