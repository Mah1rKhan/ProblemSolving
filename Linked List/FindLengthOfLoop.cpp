/*
Problem Description : Given the head of a singly linked list, return the length
(number of nodes) of the loop if a loop exists; otherwise return 0.

for ex.
List : 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 4 (7 points back to 4)

Output : 4 (loop nodes are 4, 5, 6, 7)

Note : Returns 0 if the list is empty (head == nullptr) or contains no cycle. Supports
self-loops (returns 1).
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
Algorithm Used : Hash Map (Node Address and Distance Tracking)
Intuition : Store each node along with its distance from the start of the list in a
map. If a loop exists and a node is visited again, loop length = current distance of
node - previous distance.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the number of nodes
in the linked list.

Aux. Space Req. : O(N)
For the unordered_map storing visited node pointers.

Note : Returns 0 if the list is empty or has no loop. Identifies loops by node pointer
address, not node data.
*/
int lengthOfLoop1(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return 0;
    }

    ListNode *c = head;
    int dist = 1;
    unordered_map<ListNode *, int> mpp;

    while (c != nullptr)
    {
        if (mpp.find(c) != mpp.end())
        {
            return dist - mpp[c];
        }
        mpp[c] = dist;
        dist++;
        c = c->next;
    }
    return 0;
}

int getLength(ListNode *slow, ListNode *fast)
{
    int count = 1;
    fast = fast->next;
    while (fast != slow)
    {
        count++;
        fast = fast->next;
    }
    return count;
}

/*
Algorithm Used : Floyd's Cycle Detection (Slow and Fast Pointers)
Intuition : Use the two-pointer approach: if there is a loop in the LL, let the
distance between slow and fast nodes be d. With every iteration, d decreases as slow
moves 1 step and fast moves 2 steps; when d == 0, slow and fast overlap, meaning there
is a loop. Once detected, find the length of the loop by traversing once again around
the loop.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (at most O(N) to detect the cycle +
O(L) to count the L nodes in the loop).

Aux. Space Req. : O(1)

Note : Returns 0 if the list is empty or has no loop. Supports self-loops of length 1.
*/
int lengthOfLoop2(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return 0;
    }

    ListNode *slow = head;
    ListNode *fast = head;

    while (fast != nullptr && fast->next != nullptr)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            return getLength(slow, fast);
        }
    }
    return 0;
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

    int length = lengthOfLoop2(head);

    if (length)
    {
        cout << "LL have a cycle" << endl;
        cout << "The length of loop : " << length;
    }

    else
    {
        cout << "LL does not have cycle";
    }

    return 0;
}