/*
Problem Description : Given a sorted doubly linked list and a target integer sum, find
all pairs of nodes whose data values add up to sum.

for ex.
DLL : 0 <-> 1 <-> 2 <-> 3 <-> 4 <-> 5 <-> 6 <-> 7 <-> 8 <-> 9
sum = 8

Output : {0,8} {1,7} {2,6} {3,5}

Note : Assumes the doubly linked list is sorted in ascending order. Returns an empty
vector if fewer than 2 nodes exist. findPairs1 breaks early when val1 > sum (fails with
negative numbers) and can emit duplicate pairs when duplicate values exist, whereas
findPairs2 crashes on an empty list (head == nullptr) and stops when
left->data >= right->data (missing equal-value pairs and duplicate combinations).
*/

#include <iostream>
using namespace std;

class ListNode
{
public:
    int data;
    ListNode *next;
    ListNode *prev;

    ListNode(int data, ListNode *next = nullptr, ListNode *prev = nullptr)
    {
        this->data = data;
        this->next = next;
        this->prev = prev;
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

ListNode *arrayToDLL(vector<int> &arr)
{
    if (arr.empty())
        return nullptr;

    ListNode *head = new ListNode(arr[0]);
    ListNode *c = head;

    for (int i = 1; i < arr.size(); i++)
    {
        ListNode *temp = new ListNode(arr[i]);
        c->next = temp;
        temp->prev = c;
        c = c->next;
    }
    return head;
}

/*
Algorithm Used : Brute Force (Nested Loops with Sorted Early Pruning)
Intuition : Fix one node c1 at a time and scan every subsequent node c2 to check if
val1 + val2 equals sum, recording matching pairs and breaking early when val1 or
val1 + val2 exceeds sum since the list is sorted.

Time Complexity : O(N^2)
In the worst case, where N is the number of nodes in the doubly linked list.

Aux. Space Req. : O(1)
Excluding the output vector (up to O(N^2) including ans when duplicates form quadratic
pairs).

Note : Requires the list to be sorted in ascending order. Breaks early if val1 > sum,
which misses valid pairs if negative values exist (e.g., val1 = -2, val2 = -1,
sum = -3). May overflow 32-bit int on val1 + val2 for extreme values.
*/
vector<pair<int, int>> findPairs1(ListNode *head, int sum)
{
    vector<pair<int, int>> ans;

    if (head == nullptr || head->next == nullptr)
    {
        return ans;
    }

    ListNode *c1 = head;

    while (c1 != nullptr)
    {
        int val1 = c1->data;

        if (val1 > sum)
            break;

        ListNode *c2 = c1->next;

        while (c2 != nullptr)
        {
            int val2 = c2->data;

            if (val1 + val2 == sum)
            {
                ans.push_back({val1, val2});
            }
            else if (val1 + val2 > sum)
                break;

            c2 = c2->next;
        }
        c1 = c1->next;
    }
    return ans;
}

ListNode *findTail(ListNode *head)
{
    if (head == nullptr || head->next == nullptr)
        return head;
    ListNode *c = head;
    while (c->next != nullptr)
    {
        c = c->next;
    }
    return c;
}

/*
Algorithm Used : Two Pointers (Opposite Ends Convergence)
Intuition : Use two pointers starting at the head (left) and tail (right) of the sorted
doubly linked list. If left->data + right->data equals sum, record the pair and move
both pointers inward; if smaller, advance left forward; otherwise, move right
backward until left->data >= right->data.

Time Complexity : O(N)
Where N is the number of nodes in the doubly linked list (O(N) to find tail + O(N)
two-pointer scan).

Aux. Space Req. : O(1)
Excluding the output vector (O(N) including ans).

Note : Requires a non-empty doubly linked list sorted in strictly increasing (distinct)
order. Dereferences nullptr if head == nullptr. Stops when left->data >= right->data,
so pairs of equal values (e.g., sum/2 + sum/2) and duplicate combinations are skipped.
May overflow 32-bit int on val1 + val2 for extreme values.
*/
vector<pair<int, int>> findPairs2(ListNode *head, int sum)
{
    vector<pair<int, int>> ans;
    ListNode *left = head;
    ListNode *right = findTail(head);

    while (left->data < right->data)
    {
        int val1 = left->data, val2 = right->data;
        if (val1 + val2 == sum)
        {
            ans.push_back({val1, val2});
            left = left->next;
            right = right->prev;
        }

        else if (val1 + val2 < sum)
        {
            left = left->next;
        }
        else
        {
            right = right->prev;
        }
    }
    return ans;
}

int main()
{
    vector<int> arr = {0, 1, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ListNode *head = arrayToDLL(arr);
    display(head);

    vector<pair<int, int>> pairs = findPairs2(head, 8);

    for (auto pair : pairs)
    {
        cout << '{' << pair.first << ',' << pair.second << '}' << ' ';
    }

    return 0;
}