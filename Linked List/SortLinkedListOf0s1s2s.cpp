/*
Problem Description : Given the head of a singly linked list containing only 0s, 1s,
and 2s, sort the linked list in ascending order and return the head of the sorted list.

for ex.
List : 1 -> 2 -> 0 -> 0 -> 0 -> 1 -> 2 -> 0 -> 1 -> 1 -> 0 -> 2 -> NULL

Sorted List : 0 -> 0 -> 0 -> 0 -> 0 -> 1 -> 1 -> 1 -> 1 -> 2 -> 2 -> 2 -> NULL

Note : Assumes all node values are 0, 1, or 2 (any other value falls into the 2s
branch). Handles empty lists and single-node lists. segregate1 overwrites node data
values, whereas segregate2 re-links node pointers (with a bug when no 1s are present).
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
Algorithm Used : Brute Force (Frequency Counting and Two-Pass Overwrite)
Intuition : Keep count of 0s, 1s, and 2s. In the second iteration, assign the values
to nodes in respective order for their respective count times.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (two linear passes).

Aux. Space Req. : O(1)

Note : Overwrites node data values in-place rather than re-linking pointers. Assumes
all node values are 0, 1, or 2 (any value other than 0 or 1 is counted and overwritten
as 2).
*/

ListNode *segregate1(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    int count0 = 0, count1 = 0, count2 = 0;

    ListNode *c = head;

    while (c != nullptr)
    {
        if (c->data == 0)
        {
            count0++;
        }
        else if (c->data == 1)
        {
            count1++;
        }
        else
        {
            count2++;
        }
        c = c->next;
    }

    c = head;

    while (c != nullptr)
    {
        if (count0 > 0)
        {
            c->data = 0;
            count0--;
        }
        else if (count1 > 0)
        {
            c->data = 1;
            count1--;
        }
        else
        {
            c->data = 2;
            count2--;
        }
        c = c->next;
    }

    return head;
}

/*
Algorithm Used : Three-List Partitioning (Dummy Head Pointer Manipulation)
Intuition : Link all 0s to the zero pointer, 1s to the one pointer, and 2s to the two
pointer. Then link the last node of 0s to the head of 1s (via oneHead->next), link the
last node of 1s to the head of 2s (via twoHead->next), and make the last node of 2s
nullptr.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (single pass).

Aux. Space Req. : O(1)
Uses three dummy ListNode allocations and constant pointer variables; dummy nodes are
not freed.

Note : Re-links node pointers in-place while preserving relative order within each
value group. Assumes values are 0, 1, or 2 (other values go into the 2s list). Caveat:
because zero->next = oneHead->next is assigned before one->next = twoHead->next, if
the list has no 1s, all 2s are dropped from the returned list.
*/

ListNode *segregate2(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    ListNode *zeroHead = new ListNode(-1);
    ListNode *zero = zeroHead;
    ListNode *oneHead = new ListNode(-1);
    ListNode *one = oneHead;
    ListNode *twoHead = new ListNode(-1);
    ListNode *two = twoHead;

    ListNode *c = head;

    while (c != nullptr)
    {
        if (c->data == 0)
        {
            zero->next = c;
            if (zero->next != nullptr)
            {
                zero = zero->next;
            }
        }
        else if (c->data == 1)
        {
            one->next = c;
            if (one->next != nullptr)
            {
                one = one->next;
            }
        }
        else
        {
            two->next = c;
            if (two->next != nullptr)
            {
                two = two->next;
            }
        }
        c = c->next;
    }
    two->next = nullptr;
    zero->next = oneHead->next;
    one->next = twoHead->next;
    return zeroHead->next;
}

int main()
{
    vector<int> arr = {1, 2, 0, 0, 0, 1, 2, 0, 1, 1, 0, 2};
    ListNode *head = arrToLinkedList(arr);

    display(head);

    head = segregate2(head);
    display(head);

    return 0;
}