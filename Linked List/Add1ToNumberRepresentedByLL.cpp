/*
Problem Description : Given a non-negative integer represented as a singly linked list
where each node stores a single digit in most-significant-digit-first order, add 1 to
the number and return the head of the resulting linked list in the same order.

for ex.
head = 9 -> 9 -> 9 -> NULL

1 -> 0 -> 0 -> 0 -> NULL

Note : Each node's data is assumed to be a single digit (0-9) in normal left-to-right
order (most significant digit at head). Modifies the input linked list in-place
(prepending a new node only if all digits are 9). If head is nullptr, returns a
single-node list with value 1.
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

ListNode *reverseSinglyLL(ListNode *head)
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

ListNode *arrayToLinkedList(vector<int> &arr)
{
    int n = arr.size();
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

/*
Algorithm Used : Reverse, Carry Propagation, and Reverse Back
Intuition : Reverse the number (linked list), add 1 from the reversed head while
propagating any carry, then reverse the list back (prepending a new node if carry
remains).

Time Complexity : O(N)
Where N is the number of nodes in the linked list (two full reversals plus up to one
pass for carry propagation).

Aux. Space Req. : O(1)
Iterative in-place reversals; allocates at most one new node for an overflow carry.

Note : Mutates the input linked list in-place. Assumes each node contains a valid digit
(0-9). If head is nullptr, creates and returns a single node with value 1.
*/

ListNode *addOne1(ListNode *head)
{
    head = reverseSinglyLL(head);

    int carry = 1;

    ListNode *c = head;

    while (c != nullptr && carry != 0)
    {
        int num = c->data + carry;
        c->data = num % 10;
        carry = num / 10;
        c = c->next;
    }

    head = reverseSinglyLL(head);

    if (carry)
    {
        ListNode *temp = new ListNode(carry);
        temp->next = head;
        head = temp;
    }
    return head;
}

int main()
{

    vector<int> num = {9, 9, 9};

    ListNode *head = arrayToLinkedList(num);
    display(head);

    head = addOne1(head);
    display(head);

    return 0;
}