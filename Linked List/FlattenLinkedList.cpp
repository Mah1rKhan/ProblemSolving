/*
Problem Description : Given a multi-level linked list where each top-level node has a
next pointer to the next top-level node and a child pointer to a sorted vertical
sub-list, flatten all nodes into a single sorted list connected via child pointers.

for ex.
List :
3 -> 2 -> 1
     |    |
    10    7
          |
         11
          |
         12

Flattened List (via child pointers) : 1 -> 2 -> 3 -> 7 -> 10 -> 11 -> 12

Note : Assumes each vertical child sub-list is already sorted in ascending order.
Modifies links in-place and chains the flattened result along child pointers (not next
pointers). Returns nullptr if head is nullptr.
*/

#include <iostream>
using namespace std;

class ListNode
{
public:
    int data;
    ListNode *next;
    ListNode *child;

    ListNode(int data, ListNode *next = nullptr, ListNode *child = nullptr)
    {
        this->data = data;
        this->next = next;
        this->child = child;
    }
};

void displayChild(ListNode *head)
{
    ListNode *c = head;

    while (c != nullptr)
    {
        cout << c->data << ' ';
        c = c->child;
    }
    cout << endl;
}

void display(ListNode *head)
{
    ListNode *c = head;

    while (c != nullptr)
    {
        displayChild(c);
        c = c->next;
    }
    cout << endl;
}

ListNode *merge(ListNode *head1, ListNode *head2)
{
    ListNode *dummy = new ListNode(-1);
    ListNode *c = dummy;

    ListNode *c1 = head1, *c2 = head2;

    while (c1 != nullptr && c2 != nullptr)
    {
        if (c1->data < c2->data)
        {
            c->child = c1;
            c = c1;
            c1 = c1->child;
        }
        else
        {
            c->child = c2;
            c = c2;
            c2 = c2->child;
        }
        c->next = nullptr;
    }

    if (c1)
    {
        c->child = c1;
    }
    else
    {
        c->child = c2;
    }
    if (dummy->child)
    {
        dummy->child->next = nullptr;
    }
    return dummy->child;
}

/*
Algorithm Used : Recursion and Two-Way Sorted List Merge
Intuition : Recursively go to the last parent chain and merge the last two parent
chains into one parent chain. Recursively repeat this for all chains so that in the
end, all chains get merged into a single chain.

Time Complexity : O(M^2 * K) = O(M * T)
Where M is the number of top-level (next) nodes, K is the maximum length of a child
sub-list, and T is the total number of nodes.

Aux. Space Req. : O(M)
For the recursion stack along next pointers (also allocates M - 1 unfreed dummy nodes
in merge).

Note : Assumes each child sub-list is sorted in ascending order. Modifies the input
structure in-place; if head1 is never advanced in merge, its original next pointer may
remain non-null on the tail node.
*/
ListNode *flattenLL(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    ListNode *mergedHead = flattenLL(head->next);
    head = merge(head, mergedHead);
    return head;
}

int main()
{

    ListNode *Node1 = new ListNode(3);
    ListNode *head = Node1;
    ListNode *Node2 = new ListNode(2);
    ListNode *Child2_1 = new ListNode(10);
    Node2->child = Child2_1;

    Node1->next = Node2;

    ListNode *Node3 = new ListNode(1);
    ListNode *Child3_1 = new ListNode(7);
    ListNode *Child3_2 = new ListNode(11);
    ListNode *Child3_3 = new ListNode(12);

    Node2->next = Node3;
    Node3->child = Child3_1;
    Child3_1->child = Child3_2;
    Child3_2->child = Child3_3;

    display(head);

    head = flattenLL(head);

    display(head);

    return 0;
}
