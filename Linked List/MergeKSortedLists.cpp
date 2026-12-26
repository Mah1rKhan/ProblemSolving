/*
Problem Description : Given a vector containing the heads of k sorted singly linked
lists, merge all k lists into a single sorted linked list and return its head.

for ex.
lists = [
  1 -> 2 -> 4 -> 8 -> 16,
  1 -> 3 -> 9 -> 27,
  1 -> 4 -> 16,
  1 -> 5 -> 25
]

output = 1 -> 1 -> 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 8 -> 9 -> 16 -> 16 -> 25 -> 27

Note : Assumes each input list is sorted in non-decreasing order. Merges nodes in-place
by relinking pointers. Individual entries in lists may be nullptr; however,
mergeKSortedLists1 requires lists to be non-empty (lists.size() >= 1), whereas
mergeKSortedLists2 handles an empty vector as well.
*/
#include <iostream>
using namespace std;

class ListNode
{
public:
    int data;
    ListNode *next;

    ListNode(int data, ListNode *next = nullptr)
    {
        this->data = data;
        this->next = next;
    }
};

void display(ListNode *head)
{
    if (head == nullptr)
        return;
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
    if (n == 0)
        return nullptr;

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

ListNode *merge(ListNode *head1, ListNode *head2)
{
    if (head1 == nullptr)
    {
        return head2;
    }
    if (head2 == nullptr)
    {
        return head1;
    }

    ListNode *dummy = new ListNode(-1);
    ListNode *c = dummy, *c1 = head1, *c2 = head2;

    while (c1 != nullptr && c2 != nullptr)
    {
        if (c1->data <= c2->data)
        {
            c->next = c1;
            c1 = c1->next;
        }
        else
        {
            c->next = c2;
            c2 = c2->next;
        }
        c = c->next;
    }

    if (c1)
    {
        c->next = c1;
    }
    else
    {
        c->next = c2;
    }
    return dummy->next;
}

/*
Algorithm Used : Sequential Two-Way Merge (Iterative Merging using merge helper)
Intuition : Merge all remaining lists one by one into the first list in sorted order
using the two-sorted-list merge helper.

Time Complexity : O(k * N)
Where k is the number of lists and N is the total number of nodes across all lists
(equivalent to O(k^2 * L) when each list has average length L).

Aux. Space Req. : O(1)
Extra pointer space for relinking nodes (note: the merge helper allocates k - 1 unfreed
dummy ListNode objects on the heap).

Note : Assumes lists is non-empty (accesses lists[0], so lists.size() == 0 causes
out-of-bounds access). Requires each input list to be sorted in non-decreasing order
and modifies input lists in-place.
*/
ListNode *mergeKSortedLists1(vector<ListNode *> &lists)
{
    ListNode *head = lists[0];
    int k = lists.size();

    for (int i = 1; i < k; i++)
    {
        head = merge(head, lists[i]);
    }
    return head;
}

/*
Algorithm Used : Min-Heap / Priority Queue (K-Way Merge)
Intuition : Use a min priority queue to store the head of each non-empty list so the
node with the smallest value is always on top. Repeatedly pop the smallest node, link it
to the merged chain, and push its next node into the priority queue until all nodes are
linked into a single sorted list.

Time Complexity : O(k + N log k)
Where k is the number of lists and N is the total number of nodes across all lists
(simplifies to O(N log k) when lists are non-empty).

Aux. Space Req. : O(k)
For storing at most one node per list in the priority queue (plus one unfreed dummy
node).

Note : Safely handles an empty lists vector and nullptr list entries. Requires each
input list to be sorted in non-decreasing order and modifies input lists in-place by
relinking pointers.
*/
ListNode *mergeKSortedLists2(vector<ListNode *> &lists)
{
    int n = lists.size();
    priority_queue<pair<int, ListNode *>, vector<pair<int, ListNode *>>, greater<pair<int, ListNode *>>> pq;

    for (int i = 0; i < n; i++)
    {
        if (lists[i] != nullptr)
        {
            pq.push({lists[i]->data, lists[i]});
        }
    }

    ListNode *dummy = new ListNode(-1);
    ListNode *currNode = dummy;

    while (!pq.empty())
    {
        auto it = pq.top();
        pq.pop();
        if (it.second->next)
        {
            pq.push({it.second->next->data, it.second->next});
        }
        currNode->next = it.second;
        currNode = currNode->next;
    }
    return dummy->next;
}

int main()
{
    vector<vector<int>> arr = {{1, 2, 4, 8, 16}, {1, 3, 9, 27}, {1, 4, 16}, {1, 5, 25}};
    int k = arr.size();
    vector<ListNode *> lists;

    for (int i = 0; i < k; i++)
    {
        ListNode *temp = arrayToLL(arr[i]);
        display(temp);
        lists.push_back(temp);
    }

    ListNode *head = mergeKSortedLists2(lists);
    display(head);

    return 0;
}