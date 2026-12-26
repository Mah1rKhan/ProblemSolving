/*
Problem Description : Given the head of a singly linked list and a non-negative integer
K, rotate the linked list by K positions (either left or right) and return the head of
the modified list.

for ex.
List : 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> NULL, K = 2

Left Rotation by 2  : 3 -> 4 -> 5 -> 6 -> 7 -> 1 -> 2 -> NULL
Right Rotation by 2 : 6 -> 7 -> 1 -> 2 -> 3 -> 4 -> 5 -> NULL

Note : Modifies the linked list in-place by re-linking pointers. Handles empty lists,
single-node lists, and K >= length (reduced via modulo). Assumes K >= 0. In this file's
implementation, leftRotateByKNodes performs a right rotation (moves the last K % len
nodes to the front), whereas rightRotateByKNodes performs a left rotation (moves the
first K % len nodes to the back).
*/

#include <iostream>
using namespace std;

class ListNode
{
public:
    int data;
    ListNode *next;

    ListNode(int data, ListNode *next = nullptr)
    {
        this->data = data;
        this->next = next;
    }
};

void display(ListNode *head)
{
    if (head == nullptr)
        return;
    ListNode *c = head;

    while (c != nullptr)
    {
        cout << c->data << ' ';
        c = c->next;
    }
    cout << endl;
}

ListNode *arrayToLL(vector<int> &arr)
{
    int n = arr.size();
    if (n == 0)
        return nullptr;

    ListNode *head = new ListNode(arr[0]);
    ListNode *c = head;

    for (int i = 1; i < n; i++)
    {
        ListNode *temp = new ListNode(arr[i]);
        c->next = temp;
        c = c->next;
    }
    return head;
}

ListNode *getNthNode(ListNode *head, int n)
{
    int count = 1;
    ListNode *c = head;

    while (c->next != nullptr && count != n)
    {
        c = c->next;
        count++;
    }
    return c;
}

/*
Algorithm Used : Circular Link and Break (Two-Pass Pointer Manipulation)
Intuition : Follow these steps:
1. Find the length (len) and last node (tailNode) of the linked list.
2. Reduce k using k = k % len (return head if k == 0).
3. Find newTail = (len - k)th node, set tailNode->next = head, head = newTail->next,
and newTail->next = nullptr.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (one pass to find length and tail,
one pass to locate the new tail).

Aux. Space Req. : O(1)

Note : Modifies the list in-place and reduces K using K % len. Assumes K >= 0. Note
that despite its name, cutting at the (len - k)th node moves the last k nodes to the
front, performing a right rotation by K % len.
*/
ListNode *leftRotateByKNodes(ListNode *head, int k)
{
    if (head == nullptr || head->next == nullptr)
        return head;

    ListNode *tailNode = head;
    int len = 1;

    while (tailNode->next != nullptr)
    {
        tailNode = tailNode->next;
        len++;
    }

    k = k % len;

    if (k == 0)
        return head;

    ListNode *newTail = getNthNode(head, len - k);
    tailNode->next = head;
    head = newTail->next;
    newTail->next = nullptr;
    return head;
}

/*
Algorithm Used : Circular Link and Break (Two-Pass Pointer Manipulation)
Intuition : Follow these steps:
1. Find the length (len) and last node (tailNode) of the linked list.
2. Convert k via k = k % len and k = (len - k) % len (return head if k == 0).
3. Find newTail = (len - k)th node, set tailNode->next = head, head = newTail->next,
and newTail->next = nullptr.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (one pass to find length and tail,
one pass to locate the new tail).

Aux. Space Req. : O(1)

Note : Modifies the list in-place and reduces K using K % len. Assumes K >= 0. Note
that despite its name, replacing k with (len - k) % len and cutting at the
(len - k)th node moves the first K % len nodes to the back, performing a left rotation
by K % len.
*/
ListNode *rightRotateByKNodes(ListNode *head, int k)
{
    if (head == nullptr || head->next == nullptr)
        return head;

    ListNode *tailNode = head;
    int len = 1;

    while (tailNode->next != nullptr)
    {
        tailNode = tailNode->next;
        len++;
    }

    k = k % len;
    k = len - k;
    k = k % len;

    if (k == 0)
        return head;

    ListNode *newTail = getNthNode(head, len - k);
    tailNode->next = head;
    head = newTail->next;
    newTail->next = nullptr;
    return head;
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7};
    ListNode *head = arrayToLL(arr);
    display(head);

    int k = 16;

    head = rightRotateByKNodes(head, k);

    display(head);

    return 0;
}