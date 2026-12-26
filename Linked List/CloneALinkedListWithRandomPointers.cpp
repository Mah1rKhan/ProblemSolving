/*
Problem Description : Given the head of a singly linked list where each node has both
a next pointer and a random pointer (pointing to any node in the list or nullptr),
create and return a deep copy of the list.

for ex.
7 (random -> NULL) -> 13 (random -> 7) -> 11 (random -> 1)
-> 10 (random -> 11) -> 1 (random -> 7) -> NULL

A newly allocated list with identical node values and equivalent next and random
pointer structure (none of the copied nodes point to nodes in the original list).

Note : If head is nullptr, returns nullptr. Random pointers may be nullptr or point to
any node in the list (including earlier nodes, later nodes, or the node itself). The
original list must remain intact with its original next and random pointers restored.
*/

#include <iostream>
#include <unordered_map>
using namespace std;

class ListNode
{
public:
    int data;
    ListNode *next;
    ListNode *random;

    ListNode(int data, ListNode *next = nullptr, ListNode *random = nullptr)
    {
        this->data = data;
        this->next = next;
        this->random = random;
    }
};

void display(ListNode *head)
{
    ListNode *c = head;

    while (c != nullptr)
    {
        cout << '{' << c << ": " << c->data << " , ";
        if (c->random != nullptr)
        {
            cout << c->random << " : " << c->random->data << "} ";
        }
        else
        {
            cout << "NULL} ";
        }
        c = c->next;
    }
    cout << endl
         << endl;
}

/*
Algorithm Used : Hash Map (Original-to-Copy Node Mapping)
Intuition : Firstly make a new node for each node in the given linked list and store
it in a map with key = original node, value = new node. In a second traversal, make
connections for next and random pointers using the nodes stored in the map.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the number of nodes
in the linked list.

Aux. Space Req. : O(N)
For the hash map (plus O(N) for the newly allocated deep-copied linked list).

Note : Does not modify the original list. Handles nullptr head and nullptr next/random
pointers because unordered_map::operator[] default-initializes missing pointer values
to nullptr.
*/

ListNode *makeDeepCopy1(ListNode *head)
{
    unordered_map<ListNode *, ListNode *> mpp;

    ListNode *c = head;

    while (c != nullptr)
    {
        ListNode *newNode = new ListNode(c->data);
        mpp[c] = newNode;
        c = c->next;
    }

    c = head;

    while (c != nullptr)
    {
        ListNode *copyNode = mpp[c];
        copyNode->next = mpp[c->next];
        copyNode->random = mpp[c->random];
        c = c->next;
    }
    return mpp[head];
}

ListNode *insertCopyInBetween(ListNode *head)
{
    ListNode *c = head;

    while (c != nullptr)
    {
        ListNode *nextNode = c->next;
        ListNode *copyNode = new ListNode(c->data);
        copyNode->next = nextNode;
        c->next = copyNode;
        c = nextNode;
    }

    return head;
}

ListNode *connectRandomPointers(ListNode *head)
{
    ListNode *c = head;
    while (c != nullptr)
    {
        ListNode *copyNode = c->next;

        if (c->random)
        {
            copyNode->random = c->random->next;
        }
        else
        {
            copyNode->random = nullptr;
        }
        c = c->next->next;
    }
    return head;
}

ListNode *getDeepCopyList(ListNode *head)
{
    ListNode *temp = head;
    ListNode *dummy = new ListNode(-1);
    ListNode *c = dummy;

    while (temp != nullptr)
    {
        c->next = temp->next;
        c = c->next;

        temp->next = temp->next->next;
        temp = temp->next;
    }
    return dummy->next;
}

/*
Algorithm Used : Interweaving Copied Nodes (In-Place List Weaving without Extra Map)
Intuition : Follow these steps:
1. Create deep copy nodes in between the existing nodes to preserve the relative
   positions.
2. Connect deep copy nodes to their respective random pointers based on original
   random pointers.
3. Remove the connections with original nodes to make two separate entities.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (three linear passes).

Aux. Space Req. : O(1)
Extra working space (plus O(N) for the newly allocated deep-copied linked list).

Note : Temporarily modifies next pointers in the original list while weaving copied
nodes, then restores the original list before returning. Leaks the temporary dummy node
created in getDeepCopyList.
*/
ListNode *makeDeepCopy2(ListNode *head)
{
    // Insert copy in between
    head = insertCopyInBetween(head);
    // connect random pointers

    head = connectRandomPointers(head);

    // Return deep copy
    return getDeepCopyList(head);
}

int main()
{
    ListNode *first = new ListNode(7);
    ListNode *head = first;

    ListNode *second = new ListNode(13);
    ListNode *third = new ListNode(11);
    ListNode *fourth = new ListNode(10);
    ListNode *fifth = new ListNode(1);

    first->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = fifth;

    first->random = nullptr;
    second->random = first;
    third->random = fifth;
    fourth->random = third;
    fifth->random = first;

    display(head);

    ListNode *copyHead = makeDeepCopy2(head);
    display(copyHead);

    return 0;
}