/*
Problem Description : Given the heads of two singly linked lists that may merge in a
Y-shape, find and return the first common (intersection) node where both lists meet.

for ex.
List 1 : 1 -> 2 -> 3 -> 4 \
                           5 -> 6 -> 7
List 2 :    10 -> 20 -> 30 /

Output : Node with data 5 (remaining list: 5 6 7)

Note : Intersection is determined by node reference (memory address), not by node data.
Returns nullptr if either list is empty or if there is no intersection. Assumes both
linked lists are acyclic.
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

/*
Algorithm Used : Hash Map (Visited Node Address Lookup)
Intuition : Store the pointer and value of each node from the first linked list in an
unordered map. While traversing the second linked list, check the map for a matching
node pointer; when a match is found, return it as the intersection node.

Time Complexity : O(N1 + N2)
On average (O(N1^2 + N1 * N2) worst case due to hash collisions), where N1 and N2 are
the lengths of the two lists.

Aux. Space Req. : O(N1)
For storing all nodes of the first list in unordered_map.

Note : Returns nullptr if either list is empty or if no intersection exists. Assumes
both lists are acyclic.
*/
ListNode *findIntersectionNode1(ListNode *head1, ListNode *head2)
{
    unordered_map<ListNode *, int> mpp;

    ListNode *c1 = head1;

    while (c1 != nullptr)
    {
        mpp.insert({c1, c1->data});
        c1 = c1->next;
    }

    ListNode *c2 = head2;

    while (c2 != nullptr)
    {
        if (mpp.find(c2) != mpp.end())
        {
            return c2;
        }
        c2 = c2->next;
    }
    return nullptr;
}

/*
Algorithm Used : Length Difference Alignment
Intuition : Find the difference d in the number of nodes between both linked lists.
Move the pointer of the longer linked list d steps ahead so both lists have equal
remaining length, then advance both pointers together and compare nodes until they meet.

Time Complexity : O(N1 + N2)
Where N1 and N2 are the lengths of the two lists.

Aux. Space Req. : O(1)

Note : Returns nullptr if either list is empty or if no intersection exists. Assumes
both lists are acyclic.
*/
ListNode *findIntersectionNode2(ListNode *head1, ListNode *head2)
{
    int n1 = 0, n2 = 0, d = 0;

    ListNode *c1 = head1;
    ListNode *c2 = head2;

    while (c1 != nullptr || c2 != nullptr)
    {
        if (c1)
        {
            n1++;
            c1 = c1->next;
        }
        if (c2)
        {
            n2++;
            c2 = c2->next;
        }
    }

    c1 = head1;
    c2 = head2;

    if (n1 > n2)
    {
        d = n1 - n2;

        for (int i = 1; i <= d && c1 != nullptr; i++)
        {
            c1 = c1->next;
        }
    }
    else
    {
        d = n2 - n1;

        for (int i = 1; i <= d && c2 != nullptr; i++)
        {
            c2 = c2->next;
        }
    }

    while (c1 != nullptr && c2 != nullptr)
    {
        if (c1 == c2)
        {
            return c1;
        }
        c1 = c1->next;
        c2 = c2->next;
    }
    return nullptr;
}

/*
Algorithm Used : Two Pointers (Pointer Switching)
Intuition : Let the difference in length between the two lists be d. When the shorter
list's pointer reaches the end, the longer list's pointer is d nodes behind. By
redirecting each pointer to the other list's head upon reaching nullptr, the d-node
offset cancels out so both pointers align and meet at the intersection in one loop.

Time Complexity : O(N1 + N2)
Where N1 and N2 are the lengths of the two lists.

Aux. Space Req. : O(1)

Note : Returns nullptr if either list is empty or if no intersection exists (both
pointers reach nullptr together after at most N1 + N2 steps). Assumes both lists are
acyclic.
*/
ListNode *findIntersectionNode3(ListNode *head1, ListNode *head2)
{

    if (head1 == nullptr || head2 == nullptr)
    {
        return nullptr;
    }

    ListNode *c1 = head1;
    ListNode *c2 = head2;

    while (c1 != c2)
    {
        c1 = c1->next;
        c2 = c2->next;
        if (c1 == c2)
        {
            return c1;
        }

        if (c1 == nullptr)
        {
            c1 = head2;
        }

        if (c2 == nullptr)
        {
            c2 = head1;
        }
    }
    return c1;
}

int main()
{

    ListNode *first = new ListNode(1);
    ListNode *head1 = first;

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

    display(head1);

    ListNode *First = new ListNode(10);
    ListNode *Second = new ListNode(20);
    ListNode *Third = new ListNode(30);

    ListNode *head2 = First;
    First->next = Second;
    Second->next = Third;
    Third->next = fifth;

    display(head2);

    ListNode *intersectionNode = findIntersectionNode3(head1, head2);

    display(intersectionNode);

    return 0;
}