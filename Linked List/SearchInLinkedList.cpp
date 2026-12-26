/*
Problem Description : Given the head of a singly linked list and a target integer,
determine whether the target value is present in the linked list. Return true if
found, otherwise false.

for ex.
List : 2 -> 13 -> 7 -> 11 -> 3 -> 5 -> NULL, target = 3

Output : true (3 is present in the list)

Note : Returns false if the list is empty (nullptr). Duplicate values and negative
integers are supported.
*/
#include <iostream>
using namespace std;
class ListNode
{
    public :
        int data;
        ListNode* next;


    ListNode(int data, ListNode* next)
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

void display(ListNode* head)
{
    ListNode* c = head;
    while(c)
    {
        cout << c->data << ' ';
        c = c->next;
    }
    cout << endl;
}

ListNode* arrToLinkedList(vector<int>& arr)
{
    ListNode* head = new ListNode(arr[0]);
    ListNode* c = head;
    
    for(int i=1; i<arr.size(); i++)
    {
        ListNode* temp = new ListNode(arr[i]);
        c->next = temp;
        c = c->next;
    }
    return head;
}

/*
Algorithm Used : Linear Search (Iterative Traversal)
Intuition : Traverse the linked list from head to the end using a pointer. If any
node's data equals target, return true; if the end of the list is reached without
finding target, return false.

Time Complexity : O(N)
In the worst case (when target is absent or at the last node) and O(1) in the best
case, where N is the number of nodes in the linked list.

Aux. Space Req. : O(1)

Note : Returns false immediately when head is nullptr.
*/
bool search(ListNode* head, int target)
{
    if(head == nullptr)
    {
        return false;
    }

    ListNode* c = head;

    while(c)
    {
        if(c->data == target)
        {
            return true;
        }
        c = c->next;
    }
    return false;
}


int main()
{
    vector<int> arr = {2,13,7,11,3,5};

    ListNode* head = arrToLinkedList(arr);

    display(head);

    int target = 3;
    bool result = search(head, target);

    if(result)
    {
        cout << target << " is present in the list";
    }
    else
    {
        cout << target << " is NOT present in the list";
    }

    return 0;
}