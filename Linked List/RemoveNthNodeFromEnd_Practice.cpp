/*
Problem Description : Given the head of a singly linked list and an integer n, remove
the nth node from the end of the list (1-based) and return the head of the modified
list.

for ex.
list = 9 -> 8 -> 7 -> 6 -> 5 -> 4 -> 3 -> 2 -> 1, n = 2

output = 9 -> 8 -> 7 -> 6 -> 5 -> 4 -> 3 -> 1

Note : Uses 1-based indexing from the end (n = 1 removes the last node). If the list is
empty or n exceeds the list length, head is returned unchanged. Both functions in this
file assume n >= 1 (removeNthFromEnd1 crashes when n == 0, and removeNthFromEnd2 crashes
for any n <= 0 because it lacks an n <= 0 guard).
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

ListNode *arrToLinkedList(vector<int> &arr)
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

/*
Algorithm Used : Brute Force (Two-Pass Length Counting)
Intuition : Count the total number of nodes (removing the head directly if n equals
the count). Otherwise, traverse from the start and keep decreasing the count; when it
reaches n, delete the next node.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (up to two passes).

Aux. Space Req. : O(1)

Note : Uses 1-based indexing from the end. Returns head unchanged if head is nullptr or
n > length; requires n >= 1 (n == 0 causes a null-pointer dereference at the tail,
while n < 0 leaves the list unchanged). Modifies the list in-place and deletes the
removed node.
*/
ListNode *removeNthFromEnd1(ListNode *head, int n)
{
    if (head == nullptr)
    {
        return head;
    }

    int count = 0;
    ListNode *c = head;

    while (c != nullptr)
    {
        count++;
        c = c->next;
    }

    if (n == count)
    {
        ListNode *temp = head;
        head = head->next;
        delete temp;
        return head;
    }

    else if (n > count)
    {
        return head;
    }

    c = head;

    while (c != nullptr)
    {
        count--;

        if (count == n)
        {

            ListNode *temp = c->next;
            c->next = c->next->next;
            delete temp;
            break;
        }
        c = c->next;
    }
    return head;
}

/*
Algorithm Used : Optimal (Two Pointers with N-Step Gap)
Intuition : Use two pointers and move the fast pointer n nodes ahead of the slow
pointer (if fast becomes nullptr, delete head). Advance both until fast reaches the
last node so slow reaches one node before the nth node from the end, then delete the
nth node and return head.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (single pass).

Aux. Space Req. : O(1)

Note : Uses 1-based indexing from the end. Returns head unchanged if head is nullptr or
n > length; requires n >= 1 (does not check n <= 0, so n <= 0 advances slow to the tail
and dereferences nullptr). Modifies the list in-place and deletes the removed node.
*/
ListNode *removeNthFromEnd2(ListNode *head, int n)
{
    if (head == nullptr)
    {
        return head;
    }

    ListNode *slow = head;
    ListNode *fast = head;

    int i;
    for (i = 1; i <= n && fast != nullptr; i++)
    {
        fast = fast->next;
    }

    if (i <= n)
    {
        return head;
    }

    if (fast == nullptr)
    {
        ListNode *temp = head;
        head = head->next;
        delete temp;
        return head;
    }

    while (fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next;
    }

    ListNode *temp = slow->next;
    slow->next = slow->next->next;
    delete temp;

    return head;
}

int main()
{
    vector<int> arr = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    ListNode *head = arrToLinkedList(arr);
    display(head);

    int n = 10;

    head = removeNthFromEnd2(head, n);
    display(head);

    return 0;
}