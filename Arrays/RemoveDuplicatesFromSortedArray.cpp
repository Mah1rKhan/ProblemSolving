/*
Problem Description : Given a sorted array of integers that may contain duplicates,
remove all duplicate elements in-place while preserving the relative order of the
unique elements.

for ex.
arr = {1, 1, 2, 2, 2, 3, 3, 3, 3, 4, 4, 5, 5, 5, 6}

Output :
{1, 2, 3, 4, 5, 6}

Note : The input array must be sorted in non-decreasing order. Modifies and resizes
the input vector in-place. On an empty array (size 0), countUniqueElements returns 1
instead of 0, causing removeDuplicates to resize the array to {0}.
*/
#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    for (auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

int countUniqueElements(vector<int> &arr)
{
    int i = 0;
    int n = arr.size();

    for (int j = 1; j < n; j++)
    {
        if (arr[i] != arr[j])
        {
            i++;
            arr[i] = arr[j];
        }
    }
    return i + 1;
}

/*
Algorithm Used : Two Pointers (via countUniqueElements) with In-Place Vector Resize
Intuition : Use a two-pointer approach, with one pointer (i) pointing to the unique
element and another pointer (j) for traversal in the array. When we find a
non-duplicate element during traversal, we move i one place ahead and assign that
unique element to index i; this way, i again points to the unique element index.
After finding the unique elements, we resize the array to remove duplicate elements.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Requires the input array to be sorted. Modifies and resizes the input vector
in-place. Fails on an empty vector because countUniqueElements initializes i = 0 and
returns i + 1 (1), causing arr.resize(1).
*/
void removeDuplicates(vector<int> &arr)
{
    int uniqueEle = countUniqueElements(arr);
    arr.resize(uniqueEle);
}

int main()
{
    vector<int> arr = {1, 1, 2, 2, 2, 3, 3, 3, 3, 4, 4, 5, 5, 5, 6};

    cout << "Array before duplicates removal : ";
    display(arr);

    removeDuplicates(arr);

    cout << "Array after duplicates removal : ";
    display(arr);
    return 0;
}