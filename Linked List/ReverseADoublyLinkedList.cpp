/*
Problem Description : Given the head of a doubly linked list, reverse the list and
return the head of the reversed doubly linked list.

for ex.
list = 6 <-> 11 <-> 5 <-> 7 <-> 3 <-> 2 <-> 11

output = 11 <-> 2 <-> 3 <-> 7 <-> 5 <-> 11 <-> 6

Note : Safely handles empty (nullptr) and single-node lists, as well as duplicate
values. Reverses the list in-place (reverseDoublyLinkedList1 overwrites node data using
a stack, while reverseDoublyLinkedList2 swaps prev and next pointers).
*/
#include <iostream>
using namespace std;

class ListNode
{
public:
    int data;
    ListNode *next;
    ListNode *prev;

    ListNode(int data, ListNode *next, ListNode *prev)
    {
        this->data = data;
        this->next = next;
        this->prev = prev;
    }

    ListNode(int data)
    {
        this->data = data;
        this->next = nullptr;
        this->prev = nullptr;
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

ListNode *arrToDoublyLinkedList(vector<int> &arr)
{
    if (arr.empty())
        return nullptr;

    ListNode *head = new ListNode(arr[0]);
    ListNode *c = head;

    for (int i = 1; i < arr.size(); i++)
    {
        ListNode *temp = new ListNode(arr[i]);
        c->next = temp;
        temp->prev = c;
        c = c->next;
    }
    return head;
}

/*
Algorithm Used : Brute Force (Stack-Based Data Replacement)
Intuition : Store the elements of the DLL in a stack. In a second traversal, assign
elements from stack top to bottom.

Time Complexity : O(N)
Where N is the number of nodes in the doubly linked list (two passes).

Aux. Space Req. : O(N)
For storing all node values in the stack.

Note : Reverses node values in-place by overwriting data rather than swapping node
pointers. Safely handles empty (nullptr) and single-node lists.
*/
ListNode *reverseDoublyLinkedList1(ListNode *head)
{
    stack<int> st;

    ListNode *c = head;

    while (c != nullptr)
    {
        st.push(c->data);
        c = c->next;
    }

    c = head;

    while (c != nullptr)
    {
        int ele = st.top();
        st.pop();
        c->data = ele;
        c = c->next;
    }

    return head;
}

/*
Algorithm Used : Optimal (In-Place Pointer Swapping)
Intuition : Instead of swapping the elements, just swap the prev and next links between
nodes, just like swapping two variables using a third variable.

Time Complexity : O(N)
Where N is the number of nodes in the doubly linked list (single pass).

Aux. Space Req. : O(1)

Note : Reverses the list in-place by swapping each node's prev and next pointers
(requires valid prev links on the input list). Safely handles empty (nullptr) and
single-node lists.
*/
ListNode *reverseDoublyLinkedList2(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    ListNode *last = nullptr;
    ListNode *c = head;

    while (c != nullptr)
    {
        last = c->prev;
        c->prev = c->next;
        c->next = last;
        c = c->prev;
    }
    return last->prev;
}

int main()
{

    vector<int> arr = {6, 11, 5, 7, 3, 2, 11};

    ListNode *head = arrToDoublyLinkedList(arr);

    display(head);

    head = reverseDoublyLinkedList2(head);
    display(head);

    return 0;
}