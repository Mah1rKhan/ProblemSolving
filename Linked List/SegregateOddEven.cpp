/*
Problem Description : Given the head of a singly linked list, rearrange the list so
that all nodes with even values appear before all nodes with odd values while
preserving the relative order of even elements and odd elements.

for ex.
List : 12 -> 5 -> 7 -> 3 -> 2 -> 11 -> 16 -> NULL

Modified List : 12 -> 2 -> 16 -> 5 -> 7 -> 3 -> 11 -> NULL

Note : Segregates nodes based on the parity of their data values (even values before
odd values), not node positions. Handles empty lists, single-node lists, all-even or
all-odd lists, duplicates, and negative integers. segregateEvenOdd1 overwrites node data
values, whereas segregateEvenOdd2 re-links node pointers in-place.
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
Algorithm Used : Brute Force (Two-Vector Value Partitioning)
Intuition : Store all odd elements and even elements in their respective arrays. In
the second iteration, assign each node elements from the respective arrays (even
first, then odd).

Time Complexity : O(N)
Where N is the number of nodes in the linked list (two linear passes over the list).

Aux. Space Req. : O(N)
For storing the even and odd values in separate vectors.

Note : Overwrites node data values in-place rather than modifying node pointers; returns
head unchanged if the list is empty or has a single node.
*/

ListNode *segregateEvenOdd1(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    vector<int> odd;
    vector<int> even;
    ListNode *c = head;

    while (c != nullptr)
    {
        if (c->data % 2 == 0)
        {
            even.push_back(c->data);
        }
        else
        {
            odd.push_back(c->data);
        }
        c = c->next;
    }

    c = head;

    for (int i = 0; i < even.size(); i++)
    {
        c->data = even[i];
        c = c->next;
    }

    for (int i = 0; i < odd.size(); i++)
    {
        c->data = odd[i];
        c = c->next;
    }

    return head;
}

/*
Algorithm Used : Two-List Partitioning (Dummy Head Pointer Manipulation)
Intuition : Link all odd elements to the odd pointer and link all even elements to the
even pointer; after this, link the last element of even to the first element of odd and
terminate the odd list with nullptr.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (single pass).

Aux. Space Req. : O(1)
Uses two dummy ListNode allocations and constant pointer variables; dummy nodes are not
freed.

Note : Rearranges node next pointers in-place while preserving the relative order of
even and odd values. Works correctly even when all values are even or all values are
odd; returns head unchanged if the list has fewer than 2 nodes.
*/

ListNode *segregateEvenOdd2(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    ListNode *even = new ListNode(-1);
    ListNode *evenHead = even;

    ListNode *odd = new ListNode(-1);
    ListNode *oddHead = odd;

    ListNode *curr = head;

    while (curr != nullptr)
    {
        if (curr->data % 2 == 0)
        {
            even->next = curr;
            even = even->next;
        }
        else
        {
            odd->next = curr;
            odd = odd->next;
        }

        curr = curr->next;
    }

    odd->next = nullptr;
    even->next = oddHead->next;

    return evenHead->next;
}

int main()
{
    vector<int> arr = {12, 5, 7, 3, 2, 11, 16};
    ListNode *head = arrToLinkedList(arr);

    display(head);

    head = segregateEvenOdd2(head);
    display(head);

    return 0;
}