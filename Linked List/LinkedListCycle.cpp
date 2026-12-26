/*
Problem Description : Given the head of a singly linked list, determine whether the list
contains a cycle (a node whose next pointer points back to an earlier node in the list,
including itself). Return true if a cycle exists, or false otherwise.

for ex.
list = 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 4 (node 7 points back to node 4)

output = true (LL have a cycle)

Note : Returns false for an empty list (nullptr) or a single node with next == nullptr.
Cycle detection checks node memory addresses (not node values), so duplicate values
alone do not create a cycle. Does not modify the list.
*/
#include <iostream>
#include <unordered_map>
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

// void display(ListNode *head)
// {
//     ListNode *c = head;
//     while (c != nullptr)
//     {
//         cout << c->data << ' ';
//         c = c->next;
//     }
//     cout << endl;
// }

/*
Algorithm Used : Hash Map (Visited Node Address Tracking)
Intuition : Store every visited node in a hash map (with its exact memory address) while
traversing the list. Whenever a node already exists in the map with the same memory
address, there is a loop in the list.

Time Complexity : O(N)
On average (O(N^2) worst case due to unordered_map hash collisions), where N is the
number of nodes in the linked list.

Aux. Space Req. : O(N)
For storing visited node pointers in the hash map.

Note : Compares node pointers rather than node values, so duplicate data values are
handled safely. Returns false if head is nullptr.
*/
bool checkCycle1(ListNode *head)
{
    if (head == nullptr)
    {
        return false;
    }

    ListNode *c = head;
    unordered_map<ListNode *, int> mpp;

    while (c != nullptr)
    {
        if (mpp.find(c) != mpp.end())
        {
            return true;
        }
        mpp.insert({c, c->data});
        c = c->next;
    }
    return false;
}

/*
Algorithm Used : Floyd's Cycle Detection (Slow and Fast Pointers / Tortoise and Hare)
Intuition : Use a two-pointer approach where slow moves 1 step and fast moves 2 steps
per iteration. If there is a loop, the distance d between fast and slow decreases by 1
each step until d == 0 and they overlap, confirming a cycle. If there is no loop, fast
or fast->next reaches nullptr.

Time Complexity : O(N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)

Note : Does not modify the linked list. Returns false if head is nullptr or has only
one node without a self-loop.
*/
bool checkCycle2(ListNode *head)
{
    if (head == nullptr)
    {
        return false;
    }

    ListNode *slow = head;
    ListNode *fast = head;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            return true;
        }
    }
    return false;
}

int main()
{

    ListNode *first = new ListNode(1);
    ListNode *head = first;

    ListNode *second = new ListNode(2);
    ListNode *third = new ListNode(3);
    ListNode *fourth = new ListNode(4);
    ListNode *fifth = new ListNode(5);
    ListNode *sixth = new ListNode(6);
    ListNode *seventh = new ListNode(7);

    first->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = fifth;
    fifth->next = sixth;
    sixth->next = seventh;

    seventh->next = fourth;

    bool hasCycle = checkCycle2(head);

    if (hasCycle)
    {
        cout << "LL have a cycle";
    }

    else
    {
        cout << "LL does not have cycle";
    }

    return 0;
}