/*
Problem Description : Given a stack of integers, reverse the order of its elements
using recursion so that the original bottom element becomes the new top element.

for ex.
stack (top to bottom) : 4 3 2 1

Reversed stack (top to bottom) : 1 2 3 4

Note : Modifies the stack in-place using only standard stack operations (top, pop,
push, empty) and recursive call frames without any auxiliary container. If the stack
is empty or contains a single element, it remains unchanged.
*/
#include <iostream>
using namespace std;

void display(stack<int> &st)
{
    stack<int> temp = st;
    while (!temp.empty())
    {
        int x = temp.top();
        temp.pop();
        cout << x << ' ';
    }
    cout << endl;
}

stack<int> arrayToStack(vector<int> &arr)
{
    stack<int> st;
    for (auto x : arr)
    {
        st.push(x);
    }
    return st;
}

void insertAtBottom(std::stack<int> &st, int item)
{
    // Base case: if stack is empty, push the item
    if (st.empty())
    {
        st.push(item);
        return;
    }

    // Hold the top element in the function call stack
    int topElement = st.top();
    st.pop();

    // Recursively travel down to the bottom
    insertAtBottom(st, item);

    st.push(topElement);
}

/*
Algorithm Used : Recursion (Pop Top, Reverse Remaining, Insert at Bottom)
Intuition : Pop the top element and hold it on the call stack, recursively reverse
the remaining stack, and then insert the held element at the bottom by popping
elements until empty, pushing the item, and pushing the popped elements back.

Time Complexity : O(N^2)
Where N is the number of elements in the stack (each of the N elements calls the
O(N) insertAtBottom helper).

Aux. Space Req. : O(N)
For the recursion call stack (combined depth of reverseStack and insertAtBottom is at
most N + 1 frames).

Note : Modifies st in-place. Very large stacks can cause stack overflow due to O(N)
recursion depth.
*/
void reverseStack(stack<int> &st)
{
    // Base case
    if (st.empty())
    {
        return;
    }

    // Pop the top element and hold it in the function call stack
    int topElement = st.top();
    st.pop();

    // Recursively reverse the remaining stack
    reverseStack(st);

    // Insert the held element at the bottom
    insertAtBottom(st, topElement);
}

int main()
{
    vector<int> arr = {1, 2, 3, 4};
    stack<int> st = arrayToStack(arr);

    cout << "Original Stack is : ";
    display(st);

    reverseStack(st);

    cout << "Reversed Stack : ";
    display(st);

    return 0;
}