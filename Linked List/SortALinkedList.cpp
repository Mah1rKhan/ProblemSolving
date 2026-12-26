/*
Problem Description : Given the head of a singly linked list, sort its elements in
ascending (non-decreasing) order and return the head of the sorted list.

for ex.
List : 9 -> 8 -> 7 -> 6 -> 5 -> 4 -> 3 -> 2 -> 1 -> NULL

Sorted List : 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9 -> NULL

Note : Handles empty lists (nullptr), single-node lists, duplicate values, and negative
integers. sortList1 sorts by overwriting node data values, whereas sortList2 sorts by
re-linking node pointers in-place.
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

/*
Algorithm Used : Brute Force (Copy to Vector and std::sort)
Intuition : Store all elements in an array, sort the array, and re-assign the
elements to nodes from head in sequence.

Time Complexity : O(N log N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(N)
For the temporary vector storing all N node values (plus O(log N) stack space used by
std::sort).

Note : Sorts by overwriting node data values in-place rather than re-linking node
pointers, so node memory addresses remain in their original sequence.
*/
ListNode *sortList1(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }
    vector<int> arr;
    ListNode *c = head;

    while (c != nullptr)
    {
        arr.push_back(c->data);
        c = c->next;
    }

    sort(arr.begin(), arr.end());

    c = head;
    int i = 0;
    while (c != nullptr)
    {
        c->data = arr[i];
        i++;
        c = c->next;
    }
    return head;
}

ListNode *findMiddle(ListNode *head)
{
    ListNode *slow = head;
    ListNode *fast = head->next;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

ListNode *mergeTwoSortedLists(ListNode *head1, ListNode *head2)
{
    if (head1 == nullptr)
    {
        return head2;
    }
    if (head2 == nullptr)
    {
        return head1;
    }

    ListNode *dummy = new ListNode(-1);
    ListNode *c1 = head1, *c2 = head2, *c = dummy;

    while (c1 != nullptr && c2 != nullptr)
    {
        if (c1->data <= c2->data)
        {
            c->next = c1;
            c1 = c1->next;
        }
        else
        {
            c->next = c2;
            c2 = c2->next;
        }
        c = c->next;
    }

    if (c1)
    {
        c->next = c1;
    }
    else
    {
        c->next = c2;
    }
    return dummy->next;
}

ListNode *mergeSort(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    ListNode *middleNode = findMiddle(head);
    ListNode *leftHead = head, *rightHead = middleNode->next;
    middleNode->next = nullptr;

    leftHead = mergeSort(leftHead);
    rightHead = mergeSort(rightHead);
    return mergeTwoSortedLists(leftHead, rightHead);
}

/*
Algorithm Used : Merge Sort (Top-Down Recursive Divide and Conquer)
Intuition : Use the merge sort concept:
1. Recursively divide the list into two parts until single elements remain.
2. Merge the two parts using the merge two sorted lists function during backtracking.

Time Complexity : O(N log N)
Where N is the number of nodes in the linked list (log N recursion levels, with O(N)
work per level for finding the middle and merging).

Aux. Space Req. : O(N)
Due to N - 1 unfreed dummy ListNode heap allocations across mergeTwoSortedLists calls
(O(log N) for the recursion call stack).

Note : Sorts the linked list stably by re-linking node next pointers in-place without
modifying node data values.
*/

ListNode *sortList2(ListNode *head)
{
    return mergeSort(head);
}

int main()
{
    vector<int> arr = {9, 8, 7, 6, 5, 4, 3, 2, 1};

    ListNode *head = arrayToLL(arr);
    display(head);

    head = sortList2(head);

    display(head);

    return 0;
}