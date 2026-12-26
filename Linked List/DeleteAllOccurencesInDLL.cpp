/*
Problem Description : Given the head of a doubly linked list and an integer key,
delete every node whose value equals key and return the updated head of the doubly
linked list.

for ex.
head = 0 <-> 0 <-> 1 <-> 0 <-> 2 <-> 0, key = 0

1 <-> 2

Note : Modifies the doubly linked list in-place and frees deleted nodes. Handles empty
lists (head == nullptr), key appearing at the head or tail, consecutive occurrences, and
cases where all nodes equal key (returning nullptr) or key is absent.
*/

#include <iostream>
using namespace std;

class ListNode
{
public:
    int data;
    ListNode *next;
    ListNode *prev;

    ListNode(int data, ListNode *next = nullptr, ListNode *prev = nullptr)
    {
        this->data = data;
        this->next = next;
        this->prev = prev;
    }
};

void display(ListNode *head)
{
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
    ListNode *head = new ListNode(arr[0]);
    ListNode *c = head;

    for (int i = 1; i < n; i++)
    {
        ListNode *temp = new ListNode(arr[i]);
        c->next = temp;
        temp->prev = c;
        c = temp;
    }
    return head;
}

/*
Algorithm Used : Single-Pass In-Place Pointer Relinking (Doubly Linked List Traversal)
Intuition : Do as stated in the problem while keeping edge cases in mind and handling
pointers carefully: traverse the list, and when a node equals key, update head if it
is the head, relink its prev and next neighbors, delete the node, and advance.

Time Complexity : O(N)
Where N is the number of nodes in the doubly linked list.

Aux. Space Req. : O(1)

Note : Mutates the list in-place and frees removed nodes with delete. Assumes the
initial head has head->prev == nullptr; returns nullptr if head is nullptr or all nodes
match key.
*/

ListNode *deleteAllOccurences(ListNode *head, int key)
{
    ListNode *c = head;

    while (c != nullptr)
    {
        if (c->data == key)
        {
            if (c == head)
            {
                head = c->next;
            }
            ListNode *nextNode = c->next;
            ListNode *prevNode = c->prev;

            if (nextNode != nullptr)
                nextNode->prev = prevNode;
            if (prevNode != nullptr)
                prevNode->next = nextNode;
            delete c;
            c = nextNode;
        }
        else
        {
            c = c->next;
        }
    }
    return head;
}

int main()
{
    vector<int> arr = {0, 0, 1, 0, 0, 2, 3, 0, 4, 5, 0, 6, 0, 0, 7, 0, 0};

    ListNode *head = arrayToLL(arr);
    display(head);

    head = deleteAllOccurences(head, 0);
    display(head);

    return 0;
}