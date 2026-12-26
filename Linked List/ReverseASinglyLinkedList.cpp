/*
Problem Description : Given the head of a singly linked list, reverse the linked list
and return the head of the reversed list.

for ex.
List : 6 -> 5 -> 4 -> 3 -> 2 -> 1 -> NULL

Reversed List : 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL

Note : Returns head unchanged if the list is empty (nullptr) or has only a single node.
reverseSinglyLinkedList1 reverses by overwriting node data values, whereas
reverseSinglyLinkedList2 reverses node pointers in-place.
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
Algorithm Used : Stack-Based Value Reversal (Two-Pass Traversal)
Intuition : Store all node values of the linked list in a stack during the first
traversal. In a second traversal, pop values from the stack and overwrite each node's
data from start to end.

Time Complexity : O(N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(N)
For storing node values in a stack.

Note : Modifies node data values in-place without changing node links or pointers;
returns head unchanged if the list is empty or has a single node.
*/
ListNode *reverseSinglyLinkedList1(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }

    ListNode *c = head;
    stack<int> st;

    while (c != nullptr)
    {
        st.push(c->data);
        c = c->next;
    }
    c = head;
    while (c != nullptr)
    {
        int ele = st.top();
        st.pop();
        c->data = ele;
        c = c->next;
    }
    return head;
}

/*
Algorithm Used : Iterative Three-Pointer Reversal (In-Place Pointer Manipulation)
Intuition : Traverse the list using three pointers (lastNode, currNode, and nextNode).
At each node, save the next node, point currNode->next to lastNode, and advance both
lastNode and currNode forward until currNode becomes nullptr.

Time Complexity : O(N)
Where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)

Note : Reverses the linked list in-place by re-linking node next pointers without
modifying node data values; returns head unchanged if the list is empty or has a
single node.
*/
ListNode *reverseSinglyLinkedList2(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return head;
    }
    ListNode *lastNode = nullptr;
    ListNode *currNode = head;

    while (currNode != nullptr)
    {
        ListNode *nextNode = currNode->next;
        currNode->next = lastNode;
        lastNode = currNode;
        currNode = nextNode;
    }
    return lastNode;
}

int main()
{
    vector<int> arr = {6, 5, 4, 3, 2, 1};
    ListNode *head = arrToLinkedList(arr);

    display(head);

    head = reverseSinglyLinkedList1(head);
    display(head);

    return 0;
}