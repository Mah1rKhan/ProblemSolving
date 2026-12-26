/*
Problem Description : Implement core insertion and deletion operations on a Doubly
Linked List (DLL): inserting at the beginning, at the end, at a given 1-based
position, or before a target value; and deleting from the beginning, from the end, at a
given 1-based position, or all nodes matching a target value.

for ex.
arr = [11, 12, 5, 7, 3, 2, 11]
Operation : deleteValue(head, 11)

12 5 7 3 2

Note : Position-based operations (insertAtPos, deleteAtPos) use 1-based indexing.
insertBeforeVal inserts before the first occurrence of val, whereas deleteValue deletes
all occurrences of val. All operations handle empty lists (head == nullptr) and modify
the list in-place, returning the updated head pointer.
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
Algorithm Used : Head Pointer Insertion in Doubly Linked List
Intuition : If the list is empty, create and return a new single node. Otherwise,
create a new node, point its next to the current head, set head's prev to the new
node, and return the new node as the updated head.

Time Complexity : O(1)

Aux. Space Req. : O(1)

Note : Handles empty list (head == nullptr) by returning a new single-node list.
Assumes head is the first node of the list (head->prev == nullptr).
*/
ListNode *insertAtBegin(ListNode *head, int x)
{
    if (head == nullptr)
    {
        return new ListNode(x);
    }
    ListNode *temp = new ListNode(x);
    head->prev = temp;
    temp->next = head;
    return temp;
}

/*
Algorithm Used : Linear Traversal to Tail and Insertion in Doubly Linked List
Intuition : If the list is empty, create and return a new node. Otherwise, traverse
until the last node (where next is nullptr), create a new node, link tail's next to it
and its prev to the tail, and return head.

Time Complexity : O(N)
Where N is the number of nodes in the doubly linked list (O(1) if head == nullptr).

Aux. Space Req. : O(1)

Note : Handles empty list (head == nullptr) by returning a new single-node list.
*/
ListNode *insertAtEnd(ListNode *head, int x)
{
    if (head == nullptr)
    {
        return new ListNode(x);
    }

    ListNode *c = head;

    while (c->next != nullptr)
    {
        c = c->next;
    }

    ListNode *temp = new ListNode(x);
    c->next = temp;
    temp->prev = c;
    return head;
}

/*
Algorithm Used : Positional Traversal and Pointer Relinking in Doubly Linked List
Intuition : Handle position 1 by inserting at the beginning. Otherwise, traverse
pos - 2 steps from head to reach the node just before the target position, create a
new node, and update next and prev pointers to link it between that node and its next
node.

Time Complexity : O(min(pos, N))
O(N) worst case, where N is the number of nodes in the doubly linked list.

Aux. Space Req. : O(1)

Note : Uses 1-based positioning (1 <= pos <= N + 1). If head == nullptr and pos != 1,
or if pos > N + 1, returns head unchanged. Passing pos <= 0 on a non-empty list skips
the loop and inserts after head (position 2).
*/
ListNode *insertAtPos(ListNode *head, int pos, int x)
{
    if (head == nullptr)
    {
        if (pos == 1)
        {
            return insertAtBegin(head, x);
        }
        return head;
    }

    if (pos == 1)
    {
        return insertAtBegin(head, x);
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

    if (c == nullptr)
    {
        return head;
    }

    ListNode *temp = new ListNode(x);
    temp->next = c->next;
    if (c->next != nullptr)
    {
        c->next->prev = temp;
    }
    c->next = temp;
    temp->prev = c;
    return head;
}

/*
Algorithm Used : Linear Search and Pointer Relinking in Doubly Linked List
Intuition : If the head node itself holds val, insert the new node before head and
return it as the new head. Otherwise, scan forward checking c->next->data; when val is
found, create the new node, link it between c and c->next using both next and prev
pointers, and stop.

Time Complexity : O(N)
Worst case, where N is the number of nodes in the doubly linked list (O(1) if
head->data == val).

Aux. Space Req. : O(1)

Note : Inserts before the first occurrence of val only. Returns head unchanged if
head == nullptr or val is not found in the list.
*/
ListNode *insertBeforeVal(ListNode *head, int val, int x)
{
    if (head == nullptr)
    {
        return head;
    }

    if (head->data == val)
    {
        ListNode *temp = new ListNode(x);
        temp->next = head;
        head->prev = temp;
        return temp;
    }

    ListNode *c = head;

    while (c->next != nullptr)
    {
        if (c->next->data == val)
        {
            ListNode *temp = new ListNode(x);
            temp->next = c->next;
            c->next->prev = temp;
            temp->prev = c;
            c->next = temp;
            break;
        }
        c = c->next;
    }
    return head;
}

/*
Algorithm Used : Head Pointer Removal in Doubly Linked List
Intuition : If the list is empty return head, and if it has a single node delete it
and return nullptr. Otherwise, move head to head->next, set the new head's prev to
nullptr, delete the old head, and return the updated head.

Time Complexity : O(1)

Aux. Space Req. : O(1)

Note : Safely handles empty (head == nullptr) and single-node lists, freeing the
removed node and returning nullptr when the list becomes empty.
*/
ListNode *deleteAtBegin(ListNode *head)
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
    ListNode *temp = head;
    head = head->next;
    head->prev = nullptr;
    delete temp;
    return head;
}

/*
Algorithm Used : Linear Traversal to Second-to-Last Node and Tail Removal
Intuition : Handle empty and single-node lists directly. Otherwise, traverse until
c->next->next is nullptr to stop at the second-to-last node, save the tail node, set
c->next to nullptr, delete the tail, and return head.

Time Complexity : O(N)
Where N is the number of nodes in the doubly linked list (O(1) if the list has 0 or 1
node).

Aux. Space Req. : O(1)

Note : Safely handles empty and single-node lists, freeing the removed node and
returning nullptr when the list becomes empty.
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

    while (c->next && c->next->next)
    {
        c = c->next;
    }

    ListNode *temp = c->next;
    c->next = nullptr;
    delete temp;
    return head;
}

/*
Algorithm Used : Positional Traversal and Node Unlinking in Doubly Linked List
Intuition : Handle position 1 by deleting at the beginning. Otherwise, move pos - 2
steps from head to reach the node before the target, bypass c->next by updating next
and (if non-null) prev pointers, delete the unlinked node, and return head.

Time Complexity : O(min(pos, N))
O(N) worst case, where N is the number of nodes in the doubly linked list.

Aux. Space Req. : O(1)

Note : Uses 1-based positioning (1 <= pos <= N). Returns head unchanged if
head == nullptr or pos > N. Passing pos <= 0 on a list with at least 2 nodes skips the
loop and deletes the second node (head->next).
*/
ListNode *deleteAtPos(ListNode *head, int pos)
{
    if (head == nullptr)
    {
        return head;
    }
    else if (pos == 1)
    {
        return deleteAtBegin(head);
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

    if (c == nullptr || c->next == nullptr)
    {
        return head;
    }
    ListNode *temp = c->next;
    c->next = c->next->next;

    if (c->next)
    {
        c->next->prev = c;
    }
    delete temp;
    return head;
}

/*
Algorithm Used : Single-Pass Linear Scan and In-Place Node Removal
Intuition : First remove any leading nodes matching val while advancing head and
clearing the new head's prev pointer. Then scan the remaining list, unlinking and
deleting any c->next node with data == val (updating c->next->prev when non-null) and
advancing c only when no deletion occurs.

Time Complexity : O(N)
Where N is the number of nodes in the doubly linked list.

Aux. Space Req. : O(1)

Note : Deletes ALL occurrences of val in the list (handling consecutive leading matches
and interior/tail matches). Frees deleted nodes and returns nullptr if the list is
empty or all nodes match val.
*/
ListNode *deleteValue(ListNode *head, int val)
{
    while (head != nullptr && head->data == val)
    {
        ListNode *temp = head;
        head = head->next;
        if (head != nullptr)
        {
            head->prev = nullptr;
        }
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
            if (c->next != nullptr)
            {
                c->next->prev = c;
            }
            delete temp;
        }
        else
        {
            c = c->next;
        }
    }
    return head;
}

int main()
{

    vector<int> arr = {11, 12, 5, 7, 3, 2, 11};
    // vector<int> arr = {1,11,11,11};

    ListNode *head = arrToDoublyLinkedList(arr);

    // ListNode *head = new ListNode(12);

    display(head);

    head = deleteValue(head, 11);
    display(head);

    return 0;
}