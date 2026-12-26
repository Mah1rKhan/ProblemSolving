/*
Problem Description : Given the head of a singly linked list, delete its middle node
and return the head of the modified list.

for ex.
head = 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> NULL

1 -> 2 -> 3 -> 5 -> 6 -> 7 -> NULL

Note : For a list of N nodes, the middle node is at 0-based index floor(N / 2) — so
when N is even (two middle nodes), the second middle node is deleted (e.g., for
1 -> 2 -> 3 -> 4, node 3 is deleted). If the list is empty or has only 1 node, returns
nullptr (deleting the single node if present). Modifies the list in-place.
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
    while (c != nullptr)
    {
        cout << c->data << ' ';
        c = c->next;
    }
    cout << endl;
}



ListNode *arrayToLL(vector<int> &arr)
{
    int n = arr.size();
    ListNode *head = new ListNode(arr[0]);
    ListNode *c = head;
    for (int i = 1; i < n; i++)
    {
        ListNode *temp = new ListNode(arr[i]);
        c->next = temp;
        c = c->next;
    }
    return head;
}

/*
Algorithm Used : Slow and Fast Pointers (Tortoise and Hare with Previous Pointer)
Intuition : Use the two-pointer concept to find the middle node, and also keep track of
the previous node so that we can delete the middle node and connect the prev node to
the next node of the middle node.

Time Complexity : O(N)
Where N is the number of nodes in the linked list (fast advances 2 steps per
iteration, taking ~N/2 steps).

Aux. Space Req. : O(1)

Note : Mutates the list in-place and frees the removed middle node with delete. Returns
nullptr for an empty or single-node list (freeing the single node).
*/

ListNode *deleteMiddleOfLL1(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        delete head;
        return nullptr;
    }

    ListNode *slow = head;
    ListNode *fast = head;
    ListNode *prev = nullptr;

    while (fast != nullptr && fast->next != nullptr)
    {
        prev = slow;
        slow = slow->next;
        fast = fast->next->next;
    }

    prev->next = slow->next;
    delete slow;

    return head;
}

int main()
{
    vector<int> arr = {1, 2, 3, 4, 5, 6, 7};
    ListNode *head = arrayToLL(arr);
    display(head);

    head = deleteMiddleOfLL1(head);
    display(head);

    return 0;
}