/*
Problem Description : Given the head of a singly linked list, reorder the list so that
all nodes at odd positions appear before all nodes at even positions while preserving
the relative order within both groups, and return the head.

for ex.
list = 12 -> 5 -> 7 -> 3 -> 2 -> 11 -> 16

output = 12 -> 7 -> 2 -> 16 -> 5 -> 3 -> 11

Note : Grouping is based on 1-based node positions (1st, 3rd, 5th... before 2nd, 4th,
6th...), not on whether node values are odd or even. Empty and single-node lists are
returned unchanged. Both functions modify the list in-place (oddEvenList1 reassigns
node data, while oddEvenList2 relinks pointers).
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
Algorithm Used : Brute Force (Auxiliary Array Value Reassignment)
Intuition : Store all odd-position elements first in an array, then all even-position
elements. Assign the values to all nodes from the array.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (two passes over the list).

Aux. Space Req. : O(N)
For storing all node values in the auxiliary vector.

Note : Modifies node data values in-place without altering node links. Groups by
1-based position and returns head unchanged if the list has 0 or 1 nodes.
*/
ListNode *oddEvenList1(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    vector<int> ans;

    ListNode *c = head;

    while (c != nullptr && c->next != nullptr)
    {
        ans.push_back(c->data);
        c = c->next->next;
    }

    if (c != nullptr)
    {
        ans.push_back(c->data);
    }

    c = head->next;

    while (c != nullptr && c->next != nullptr)
    {
        ans.push_back(c->data);
        c = c->next->next;
    }

    if (c != nullptr)
    {
        ans.push_back(c->data);
    }

    c = head;

    for (int i = 0; i < ans.size(); i++)
    {
        c->data = ans[i];
        c = c->next;
    }

    return head;
}

/*
Algorithm Used : Optimal (In-Place Odd and Even Pointer Relinking)
Intuition : Link all odd-position elements to the odd pointer and all even-position
elements to the even pointer, then link the last element of odd to the first element
of even.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (single pass).

Aux. Space Req. : O(1)

Note : Modifies the list in-place by relinking next pointers while preserving relative
order within odd and even position groups. Returns head unchanged if the list has 0 or
1 nodes.
*/
ListNode *oddEvenList2(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }
    ListNode *odd = head;
    ListNode *even = head->next;
    ListNode *evenHead = head->next;

    while (even != nullptr && even->next != nullptr)
    {
        odd->next = odd->next->next;
        even->next = even->next->next;

        odd = odd->next;
        even = even->next;
    }

    odd->next = evenHead;
    return head;
}

int main()
{
    vector<int> arr = {12, 5, 7, 3, 2, 11, 16};
    ListNode *head = arrToLinkedList(arr);

    display(head);

    head = oddEvenList2(head);
    display(head);

    return 0;
}