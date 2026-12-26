/*
Problem Description : Given two non-negative integers represented as singly linked
lists with their digits stored in reverse order (least significant digit first), add
the two numbers and return the sum as a new linked list in the same reverse order.

for ex.
head1 = 5 -> 7 -> 4 -> NULL  (represents 475)
head2 = 6 -> 9 -> 8 -> NULL  (represents 896)

1 -> 7 -> 3 -> 1 -> NULL     (represents 1371)

Note : Digits are stored least-significant-digit first, and each node is assumed to
hold a single digit (0-9). Lists may have different lengths. If either head1 or head2
is nullptr, the other list is returned directly without creating new nodes.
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
        c = c->next;
    }
    return head;
}

/*
Algorithm Used : Elementary Digit-by-Digit Addition with Carry (Dummy Head)
Intuition : Since the answer has to be in reversed order only and no leading zeroes
are there in both lists, we can start adding from the left side (from heads) of both
linked lists, carrying any carryover.

Time Complexity : O(max(N1, N2))
Where N1 and N2 are the number of nodes in head1 and head2 respectively.

Aux. Space Req. : O(max(N1, N2))
For the newly created output linked list (O(1) extra working variables; returns the
non-null list directly if one input is nullptr).

Note : Allocates a new linked list for the sum when both inputs are non-null (leaving
input lists unmodified), though if either input is nullptr it returns the other
pointer directly. Also leaks the temporary dummy node.
*/

ListNode *addTwoNumbers(ListNode *head1, ListNode *head2)
{
    if (head1 == nullptr)
    {
        return head2;
    }
    else if (head2 == nullptr)
    {
        return head1;
    }

    ListNode *dummy = new ListNode(-1);
    ListNode *c = dummy;

    ListNode *c1 = head1;
    ListNode *c2 = head2;

    int carry = 0;

    while (c1 != nullptr || c2 != nullptr)
    {
        if (c1)
        {
            carry += c1->data;
            c1 = c1->next;
        }
        if (c2)
        {
            carry += c2->data;
            c2 = c2->next;
        }

        ListNode *temp = new ListNode(carry % 10);
        c->next = temp;
        c = c->next;
        carry = carry / 10;
    }

    if (carry)
    {
        c->next = new ListNode(carry);
    }
    return dummy->next;
}

int main()
{

    vector<int> arr1 = {5, 7, 4};
    vector<int> arr2 = {6, 9, 8};

    ListNode *head1 = arrayToLL(arr1);
    display(head1);

    ListNode *head2 = arrayToLL(arr2);
    display(head2);

    ListNode *head = addTwoNumbers(head1, head2);
    display(head);

    return 0;
}