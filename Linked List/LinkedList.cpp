/*
Problem Description : Implement a generic templated singly linked list class supporting insertion at head and end,
deletion at head and end, and deletion of the k-th node from the end of the list.

for ex.
List : 1 -> 2 -> 3 -> ... -> 19 -> 20
deleteKthNodeFromEnd(3)

Updated List : 1 -> 2 -> 3 -> ... -> 17 -> 19 -> 20 (deletes 18, the 3rd node from the end)

Note : k is 1-based from the end (k = 1 deletes the tail, k = N deletes the head; k > N does nothing).
Implementation caveats: insertAtEnd leaves temp->next uninitialized when appending to a non-empty list,
deleteBegin requires a non-empty list, deleteAtEnd requires at least 2 nodes, and deleteKthNodeFromEnd requires k >= 1.
*/
#include <iostream>
using namespace std;

template <typename T>
class LinkedList
{
private:
    struct ListNode
    {
        T data;
        ListNode *next;
    };

    ListNode *head;

public:
    void display()
    {
        ListNode *c = head;

        while (c)
        {
            cout << c->data << ' ';
            c = c->next;
        }
        cout << endl;
    }

    LinkedList()
    {
        head = nullptr;
    }

    void insertAtHead(T value);
    void insertAtEnd(T value);

    void deleteAtEnd();
    void deleteBegin();

    void deleteKthNodeFromEnd(int k);
};

/*
Algorithm Used : Singly Linked List Head Insertion
Time Complexity : O(1)
Aux. Space Req. : O(1) (allocates one ListNode)
Note : Handles empty lists (head == nullptr) properly.
*/
template <typename T>
void LinkedList<T>::insertAtHead(T value)
{
    ListNode *newNode = new ListNode;
    newNode->data = value;
    newNode->next = head;
    head = newNode;
}

/*
Algorithm Used : Singly Linked List Tail Insertion (Linear Traversal)
Time Complexity : O(N), where N is the number of nodes in the linked list
Aux. Space Req. : O(1) (allocates one ListNode)
Note : When appending to a non-empty list, temp->next is not initialized to nullptr, leaving it indeterminate unless memory is already zeroed.
*/
template <typename T>
void LinkedList<T>::insertAtEnd(T value)
{
    if (head == NULL)
    {
        head = new ListNode;
        head->data = value;
        head->next = NULL;
        return;
    }
    ListNode *c = head;
    while (c->next)
    {
        c = c->next;
    }
    ListNode *temp = new ListNode;
    temp->data = value;
    c->next = temp;
}

/*
Algorithm Used : Singly Linked List Tail Deletion (Linear Traversal)
Time Complexity : O(N), where N is the number of nodes in the linked list
Aux. Space Req. : O(1)
Note : Assumes the list has at least 2 nodes (N >= 2); causes null pointer dereference on empty or single-node lists.
*/
template <typename T>
void LinkedList<T>::deleteAtEnd()
{
    ListNode *c = head;
    while (c->next->next)
    {
        c = c->next;
    }

    delete c->next;
    c->next = NULL;
}

/*
Algorithm Used : Singly Linked List Head Deletion
Time Complexity : O(1)
Aux. Space Req. : O(1)
Note : Assumes the list is non-empty (head != nullptr); causes null pointer dereference on an empty list.
*/
template <typename T>
void LinkedList<T>::deleteBegin()
{
    ListNode *temp = head;
    head = head->next;
    delete temp;
}

/*
Algorithm Used : Two Pointers (Fast and Slow Offset by K Steps)
Time Complexity : O(N), where N is the number of nodes in the linked list
Aux. Space Req. : O(1)
Note : Uses 1-based indexing from the end (k = 1 deletes tail, k = N deletes head). Safely returns if head == nullptr or k > N. Requires k >= 1 (k <= 0 causes null pointer dereference on temp->next).
*/
template <typename T>
void LinkedList<T>::deleteKthNodeFromEnd(int k)
{
    if (head == NULL)
        return;

    ListNode *c1 = head;
    ListNode *c2 = head;

    // Move c2 k steps ahead
    for (int i = 0; i < k; i++)
    {
        if (c2 == NULL)
            return; // k > length
        c2 = c2->next;
    }

    // If c2 becomes NULL → delete head
    if (c2 == NULL)
    {
        ListNode *temp = head;
        head = head->next;
        delete temp;
        return;
    }

    // Move both pointers
    while (c2->next != NULL)
    {
        c1 = c1->next;
        c2 = c2->next;
    }

    // Delete node
    ListNode *temp = c1->next;
    c1->next = temp->next;
    delete temp;
}
int main()
{

    LinkedList<int> list;

    for (int i = 1; i <= 20; i++)
    {
        list.insertAtEnd(i);
    }

    list.display();

    list.deleteKthNodeFromEnd(3);

    list.display();

    return 0;
}