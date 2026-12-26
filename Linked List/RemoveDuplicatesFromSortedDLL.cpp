/*
Problem Description : Given the head of a sorted doubly linked list, remove all
duplicate nodes so that each distinct value appears only once, and return the head of
the modified list.

for ex.
list = 1 <-> 1 <-> 1 <-> 2 <-> 3 <-> 3 <-> 3 <-> 4 <-> 4 <-> 5 <-> 5 <-> 5 <->
       6 <-> 6 <-> 7 <-> 7 <-> 7

output = 1 <-> 2 <-> 3 <-> 4 <-> 5 <-> 6 <-> 7

Note : Assumes the input doubly linked list is sorted (duplicate values are adjacent).
Modifies the list in-place, deletes removed duplicate nodes, and handles empty
(nullptr) and single-node lists safely.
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

ListNode *arrayToDLL(vector<int> &arr)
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
Algorithm Used : Single-Pass Two-Pointer Traversal (In-Place Duplicate Removal)
Intuition : Keep the first occurrence, skip and delete the duplicate occurrences, and
make a connection to the next node that is not a duplicate of the current node. Repeat
this process for all nodes.

Time Complexity : O(N)
Where N is the number of nodes in the doubly linked list.

Aux. Space Req. : O(1)

Note : Requires the doubly linked list to be sorted (or have equal values grouped
contiguously). Frees duplicate nodes with delete and updates both next and prev
pointers in-place; safely returns head unchanged if head is nullptr or has one node.
*/
ListNode *removeDuplicates(ListNode *head)
{
    ListNode *c = head;

    while (c != nullptr && c->next != nullptr)
    {
        ListNode *nextNode = c->next;

        while (nextNode != nullptr && nextNode->data == c->data)
        {
            ListNode *duplicate = nextNode;
            nextNode = nextNode->next;
            delete duplicate;
        }

        c->next = nextNode;

        if (nextNode != nullptr)
            nextNode->prev = c;
        c = c->next;
    }
    return head;
}

int main()
{
    vector<int> arr = {1, 1, 1, 2, 3, 3, 3, 4, 4, 5, 5, 5, 6, 6, 7, 7, 7};

    ListNode *head = arrayToDLL(arr);
    display(head);

    head = removeDuplicates(head);
    display(head);

    return 0;
}