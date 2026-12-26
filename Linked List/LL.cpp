/*
Problem Description : Implement core singly linked list operations including counting
nodes, finding the middle node, inserting at the beginning, end, a 1-based position, or
before a target value, and deleting from the beginning, end, a 1-based position, or all
nodes matching a target value.

for ex.
List : 12 -> 5 -> 7 -> 3 -> 2 -> 11
countNodes(head)                -> 6
middleNode(head)                -> node with data 3
insertBeforeValue(head, 2, 100) -> 12 -> 5 -> 7 -> 3 -> 100 -> 2 -> 11

Note : Positional operations use 1-based indexing (pos = 1 is head). middleNode returns
the second middle node for even-length lists. deleteValue deletes all occurrences of
val, while insertBeforeValue inserts only before the first occurrence. In insertAtPos,
passing pos <= 0, pos >= 2 on an empty list, or pos == N + 2 causes undefined behavior /
null dereference.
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

/*
Algorithm Used : Linear Traversal
Intuition : Start from the head and traverse node by node until reaching nullptr,
incrementing a counter at each node to get the total length.

Time Complexity : O(N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)

Note : Returns 0 if head == nullptr. Assumes the list is acyclic.
*/
int countNodes(ListNode *head)
{
    ListNode *c = head;
    int count = 0;

    while (c)
    {
        count++;
        c = c->next;
    }

    return count;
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
Algorithm Used : Two Pointers (Slow and Fast Pointers)
Intuition : Use two pointers starting at head where slow moves 1 step and fast moves 2
steps per iteration. When fast reaches the end (nullptr or last node), slow is at the
middle node.

Time Complexity : O(N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)

Note : For even-length lists, returns the second middle node. Returns nullptr if
head == nullptr.
*/
ListNode *middleNode(ListNode *head)
{
    ListNode *slow = head;
    ListNode *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

/*
Algorithm Used : Singly Linked List Head Insertion
Intuition : Allocate a new node with the given value, point its next pointer to the
current head, and return the new node as the updated head.

Time Complexity : O(1)

Aux. Space Req. : O(1)
Allocates one ListNode.

Note : Handles empty lists (head == nullptr) and returns the new head pointer.
*/
ListNode *insertAtBegin(ListNode *head, int val)
{
    ListNode *temp = new ListNode(val);
    temp->next = head;
    return temp;
}

/*
Algorithm Used : Singly Linked List Tail Insertion (Linear Traversal)
Intuition : Allocate a new node with the given value. If the list is empty, return it as
head; otherwise traverse to the last node where next is nullptr and link its next to
the new node.

Time Complexity : O(N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)
Allocates one ListNode.

Note : If head == nullptr, creates and returns a new single-node list.
*/
ListNode *insertAtEnd(ListNode *head, int val)
{
    ListNode *temp = new ListNode(val);

    if (head == nullptr)
        return temp;

    ListNode *c = head;
    while (c->next)
        c = c->next;

    c->next = temp;
    return head;
}

/*
Algorithm Used : Linear Traversal (1-Based Positional Insertion)
Intuition : If pos is 1, insert at the head directly. Otherwise advance a pointer
pos - 2 steps to reach the node just before the target position, then link the new node
between that node and its next node.

Time Complexity : O(min(pos, N))
Where N is the number of nodes in the linked list (O(N) worst case).

Aux. Space Req. : O(1)
Allocates one ListNode on valid insertion.

Note : Uses 1-based indexing (pos = 1 inserts at head; pos = N + 1 inserts at tail).
Crashes (null dereference) if head == nullptr with pos >= 2, if pos <= 0 on an empty
list, or if pos == N + 2; if pos <= 0 on a non-empty list, inserts at position 2.
*/
ListNode *insertAtPos(ListNode *head, int pos, int val)
{
    if (pos == 1)
    {
        return insertAtBegin(head, val);
    }

    ListNode *c = head;

    for (int i = 1; i <= pos - 2; i++)
    {
        if (c == nullptr)
        {
            return head;
        }
        c = c->next;
    }
    ListNode *temp = new ListNode(val);
    temp->next = c->next;
    c->next = temp;
    return head;
}

/*
Algorithm Used : Singly Linked List Head Deletion
Intuition : Save the current head pointer in a temporary pointer, move head to
head->next, and delete the old head node.

Time Complexity : O(1)

Aux. Space Req. : O(1)

Note : Returns nullptr safely if head == nullptr.
*/
ListNode *deleteAtBegin(ListNode *head)
{
    if (head == nullptr)
    {
        return head;
    }

    ListNode *temp = head;
    head = head->next;
    delete temp;
    return head;
}

/*
Algorithm Used : Singly Linked List Tail Deletion (Linear Traversal)
Intuition : Handle empty and single-node lists directly. Otherwise traverse until
c->next->next is nullptr (the second-to-last node), delete c->next, and set c->next to
nullptr.

Time Complexity : O(N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)

Note : Safely handles empty and single-node lists, returning nullptr.
*/
ListNode *deleteAtEnd(ListNode *head)
{
    if (head == nullptr)
    {
        return head;
    }

    else if (head->next == nullptr)
    {
        delete head;
        return nullptr;
    }

    ListNode *c = head;

    while (c->next->next)
    {
        c = c->next;
    }
    ListNode *temp = c->next;
    c->next = nullptr;
    delete temp;
    return head;
}

/*
Algorithm Used : Linear Traversal (1-Based Positional Deletion)
Intuition : If pos is 1, delete the head node. Otherwise advance a pointer pos - 2 steps
to the node just before the target node (returning early if the list ends sooner), then
bypass and delete c->next.

Time Complexity : O(min(pos, N))
Where N is the number of nodes in the linked list (O(N) worst case).

Aux. Space Req. : O(1)

Note : Uses 1-based indexing (pos >= 1). Returns head unchanged if head == nullptr or
pos > N; if pos <= 0 and N >= 2, deletes the second node.
*/
ListNode *deleteAtPos(ListNode *head, int pos)
{
    if (head == nullptr)
    {
        return head;
    }
    if (pos == 1)
    {
        return deleteAtBegin(head);
    }

    ListNode *c = head;

    for (int i = 1; i <= pos - 2; i++)
    {
        if (c->next == nullptr)
        {
            return head;
        }
        c = c->next;
    }

    if (c->next == nullptr)
    {
        return head;
    }

    ListNode *temp = c->next;
    c->next = c->next->next;
    delete temp;
    return head;
}

/*
Algorithm Used : Linear Traversal (Single Pass)
Intuition : First delete any matching nodes at the front while advancing head. Then
traverse the rest of the list and whenever c->next has value val, bypass and delete it
without advancing c so consecutive matches are also removed.

Time Complexity : O(N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)

Note : Removes all occurrences of val (including consecutive matches at head or later).
Safely handles empty lists.
*/
ListNode *deleteValue(ListNode *head, int val)
{
    while (head != nullptr && head->data == val)
    {
        ListNode *temp = head;
        head = head->next;
        delete temp;
    }

    if (head == nullptr)
    {
        return head;
    }

    ListNode *c = head;

    while (c->next != nullptr)
    {
        if (c->next->data == val)
        {
            ListNode *temp = c->next;
            c->next = c->next->next;
            delete temp;
        }
        else
        {
            c = c->next;
        }
    }

    return head;
}

/*
Algorithm Used : Linear Traversal
Intuition : If the head node holds val, prepend a new node with x as the new head.
Otherwise traverse the list checking c->next->data; at the first match, insert the new
node between c and c->next and stop.

Time Complexity : O(N)
In the worst case, where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)
Allocates one ListNode when val is found.

Note : Inserts x before only the first occurrence of val. Returns head unchanged if
head == nullptr or val is not found.
*/
ListNode *insertBeforeValue(ListNode *head, int val, int x)
{
    if (head == nullptr)
    {
        return head;
    }

    else if (head->data == val)
    {
        return new ListNode(x, head);
    }

    ListNode *c = head;

    while (c->next != nullptr)
    {
        if (c->next->data == val)
        {
            ListNode *temp = new ListNode(x);
            temp->next = c->next;
            c->next = temp;
            break;
        }
        c = c->next;
    }
    return head;
}

int main()
{
    vector<int> arr = {12, 5, 7, 3, 2, 11};
    ListNode *head = arrToLinkedList(arr);

    display(head);

    int totalNodes = countNodes(head);
    cout << "Total Nodes : " << totalNodes << endl;

    head = insertBeforeValue(head, 2, 100);
    display(head);

    return 0;
}