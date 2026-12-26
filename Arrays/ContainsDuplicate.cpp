/*
Problem Description : Given an integer array, determine whether any value appears at
least twice in the array. Return true if any duplicate exists, or false if all elements
are distinct.

for ex.
arr = [1, 2, 3, 1] -> true
arr = [1, 2, 3, 4, 5] -> false

Note : An empty or single-element array has no duplicates and returns false. Printing
the boolean return value directly in C++ displays 1 for true and 0 for false.
*/
#include <iostream>
#include <unordered_map>
#include <unordered_set>
using namespace std;

void display(vector<int> &arr)
{
    for(auto x : arr)
    {
        cout << x << ' ';
    }
    cout << endl;
}

// bool containsDuplicate(vector<int> &arr)
// {
//     unordered_map<int,int> m;
//     for(int i=0; i<arr.size(); i++)
//     {
//         if(m.find(arr[i]) != m.end())
//         {
//             return true;
//         }
//         m.insert({arr[i],1});
//     }
//     return false;
// }

/*
Algorithm Used : Hash Set (unordered_set)
Intuition : Traverse the array and store seen elements in a hash set; if the current
element is already in the set, return true, otherwise return false after the loop.

Time Complexity : O(N)
On average (O(N^2) worst case due to hash collisions), where N is the size of arr.

Aux. Space Req. : O(N)
For storing seen elements in the unordered_set.
*/
bool containsDuplicate(vector<int> &arr)
{
    unordered_set<int> s;
    for(int i=0; i<arr.size(); i++)
    {
        if(s.find(arr[i]) != s.end())
        {
            return true;
        }
        s.insert(arr[i]);
    }
    return false;
}

int main()
{
    vector<int> arr = {1,2,3,4,5};
    display(arr);

    cout << containsDuplicate(arr);


    return 0;
}