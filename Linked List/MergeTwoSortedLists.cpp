/*
Problem Description : Given the heads of two sorted singly linked lists, merge both
lists into a single sorted linked list and return the head of the merged list.

for ex.
List1 = 0 -> 2 -> 4 -> 5 -> 6 -> 7 -> 9 -> NULL
List2 = 1 -> 3 -> 5 -> 8 -> NULL

Merged List = 0 -> 1 -> 2 -> 3 -> 4 -> 5 -> 5 -> 6 -> 7 -> 8 -> 9 -> NULL

Note : Assumes both input lists are sorted in non-decreasing order. Handles empty lists
(nullptr) and duplicate values, and merges nodes in-place by relinking existing
pointers.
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
Algorithm Used : Two Pointers (In-Place Merge with Dummy Node)
Intuition : Instead of forming a new linked list, change the links/pointers of the
existing nodes in-place to merge both lists without extra node space, using a dummy node
to simplify determining the start node.

Time Complexity : O(N1 + N2)
Where N1 and N2 are the number of nodes in the first and second linked lists.

Aux. Space Req. : O(1)
Relinks existing nodes in-place; allocates one unfreed dummy node on the heap.

Note : Requires both input lists to be sorted in non-decreasing order. Returns the other
list (or nullptr if both are empty) when either head is nullptr, and breaks ties in
favor of the first list.
*/
ListNode *mergeTwoSortedLL(ListNode *head1, ListNode *head2)
{
    if (head1 == nullptr)
        return head2;
    if (head2 == nullptr)
        return head1;

    ListNode *dummy = new ListNode(-1);
    ListNode *currNode = dummy;

    ListNode *c1 = head1;
    ListNode *c2 = head2;

    while (c1 != nullptr && c2 != nullptr)
    {
        if (c1->data <= c2->data)
        {
            currNode->next = c1;
            c1 = c1->next;
        }

        else
        {
            currNode->next = c2;
            c2 = c2->next;
        }
        currNode = currNode->next;
    }

    if (c1)
    {
        currNode->next = c1;
    }

    else
    {
        currNode->next = c2;
    }
    return dummy->next;
}

int main()
{
    vector<int> arr1 = {0, 2, 4, 5, 6, 7, 9};
    vector<int> arr2 = {1, 3, 5, 8};

    ListNode *head1 = arrayToLL(arr1);
    ListNode *head2 = arrayToLL(arr2);

    display(head1);
    display(head2);

    ListNode *head = mergeTwoSortedLL(head1, head2);

    display(head);

    return 0;
}