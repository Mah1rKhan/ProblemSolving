/*
Problem Description : Given two sorted arrays of integers, find their intersection
(all elements common to both arrays, preserving duplicate matches up to the minimum
frequency across both arrays).

for ex.
arr1 = [1, 2, 2, 3, 4, 4, 5, 6, 7]
arr2 = [0, 2, 2, 4, 4, 6, 6]

Intersection : [2, 2, 4, 4, 6]

Note : Both input arrays must be sorted in non-decreasing order. Duplicate common
elements appear as many times as they occur in both arrays (multiset intersection).
Returns an empty array if there are no common elements or if either array is empty.
*/
#include <iostream>
using namespace std;

void display(vector<int> &arr)
{
    for(auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

/*
Algorithm Used : Brute Force (Nested Loops with Visited Array and Early Termination)
Intuition : For each element of the first array, linearly scan the second array
using a visited array to match the first unused equal element, and break early once
the second array element becomes larger.

Time Complexity : O(N1 * N2)
Where N1 and N2 are the sizes of arr1 and arr2.

Aux. Space Req. : O(min(N1, N2))
For the visited array (plus up to O(min(N1, N2)) for the result).

Note : Requires both arrays to be sorted in non-decreasing order. Because the outer
loop iterates max(N1, N2) times over arr1 and the inner loop iterates min(N1, N2)
times over arr2, this implementation assumes arr1.size() >= arr2.size(); if
arr1.size() < arr2.size(), arr1[i] accesses out of bounds and elements of arr2 at
indices >= N1 are skipped.
*/
vector<int> intersectionOfTwoSortedArrays1(vector<int> &arr1, vector<int> &arr2)
{
    vector<int> result;
    int n1 = arr1.size();
    int n2 = arr2.size();
    vector<int> visited(min(n1,n2), 0);
    for(int i=0; i<max(n1,n2); i++)
    {
        for(int j=0; j<min(n1,n2); j++)
        {
            if(arr1[i] == arr2[j] && visited[j] == 0)
            {
                result.push_back(arr1[i]);
                visited[j]=1;
                break;
            }
            if(arr2[j] > arr1[i])
            {
                break;
            } 
        }
    }

    return result;
}

/*
Algorithm Used : Two Pointers
Intuition : Use two pointers starting at the beginning of both sorted arrays; if
elements match, add to the result and advance both pointers, otherwise advance the
pointer pointing to the smaller element.

Time Complexity : O(N1 + N2)
Where N1 and N2 are the sizes of arr1 and arr2.

Aux. Space Req. : O(1)
Extra space (up to O(min(N1, N2)) for the result).

Note : Requires both arrays to be sorted in non-decreasing order. Works for any array
sizes (including empty arrays) and preserves duplicate matches.
*/
vector<int> intersectionOfTwoSortedArrays2(vector<int> &arr1, vector<int> &arr2)
{
    vector<int> result;
    int n1 = arr1.size();
    int n2 = arr2.size();

    int i = 0, j = 0;
    while(i < n1 && j < n2)
    {
        if(arr1[i] == arr2[j])
        {   
            result.push_back(arr1[i]);   
            i++;
            j++;
        }
        else if(arr1[i] < arr2[j])
        {
            i++;
        }
        else
        {
            j++;
        }
    }
    return result;
}

int main()
{
    vector<int> arr1 = {1,2,2,3,4,4,5,6,7};
    vector<int> arr2 = {0,2,2,4,4,6,6};
    display(arr1);
    display(arr2);

    vector<int> intersection = intersectionOfTwoSortedArrays1(arr1, arr2);
    display(intersection);


    return 0;
}