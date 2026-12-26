/*
Problem Description : Given the head of a singly linked list, return the first node
where a cycle (loop) begins if a cycle exists; otherwise return nullptr.

for ex.
List : 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 4 (7 points back to 4)

Output : Node with data 4

Note : Returns nullptr if the list is empty (head == nullptr) or contains no cycle.
Identifies the cycle start by node pointer address, not node data. Supports self-loops.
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

/*
Algorithm Used : Hash Map (Visited Node Address Tracking)
Intuition : Store all nodes in a map; whenever we find that a node is repeated in the
iteration, we know that there is a cycle in the LL, and the first node that gets
repeated is the starting point of the loop.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the number of nodes
in the linked list.

Aux. Space Req. : O(N)
For the unordered_map storing visited node pointers.

Note : Returns nullptr if the list is empty or has no cycle.
*/
ListNode *getCycleStartPoint1(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return nullptr;
    }

    ListNode *c = head;
    unordered_map<ListNode *, int> mpp;

    while (c != nullptr)
    {
        if (mpp.find(c) != mpp.end())
        {
            return c;
        }
        mpp[c] = c->data;
        c = c->next;
    }
    return nullptr;
}

/*
Algorithm Used : Floyd's Cycle Detection (Slow and Fast Pointers)
Intuition : This algorithm is similar to loop detection in an LL and combines it with
the optimal solution for the intersection of two linked lists:
1. Detect the loop using two pointers, slow and fast.
2. When a loop is detected, treat the whole loop and the non-looped part as two
   separate LLs by resetting slow to head.
3. Advance slow and fast one step at a time to find their intersecting node, where the
   non-looped LL ends and the loop starts (the starting point of the loop, which can
   also be proved mathematically).

Time Complexity : O(N)
Where N is the number of nodes in the linked list (phase 1 detects the meeting point
and phase 2 locates the cycle start).

Aux. Space Req. : O(1)

Note : Returns nullptr if the list is empty or has no cycle. Does not modify the linked
list.
*/
ListNode *getCycleStartPoint2(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return nullptr;
    }
    ListNode *slow = head;
    ListNode *fast = head;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            slow = head;
            while (slow != fast)
            {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }
    return nullptr;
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

    ListNode *startingPoint = getCycleStartPoint2(head);

    if (startingPoint != nullptr)
    {
        cout << "LL have a cycle" << endl;
        cout << "Starting point of the cycle : " << startingPoint->data;
    }

    else
    {
        cout << "LL does not have cycle";
    }

    return 0;
}
