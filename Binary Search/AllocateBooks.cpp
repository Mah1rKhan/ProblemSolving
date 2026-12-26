/*
Problem Description : Given an array representing the number of pages in each book
and an integer representing the number of students, distribute all books among the
students so that the maximum number of pages assigned to any student is minimized. Each
student must receive at least one book, books cannot be split, and each student must be
assigned contiguous books in the given order. Return -1 if allocation is not possible.

for ex.
arr = [12, 34, 67, 90], students = 2

Minimum of maximum pages : 113
(Allocating [12, 34, 67] and [90] gives max pages = 113, which is the smallest
possible)

Note : Allocation is impossible (returns -1) when students > number of books. Assumes a
non-empty array of positive page counts and students >= 1.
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

int countStudents(vector<int> &arr, int pages)
{
    int studentCount = 1;
    int pagesCount = 0;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        if (pagesCount + arr[i] <= pages)
        {
            pagesCount += arr[i];
        }
        else
        {
            studentCount++;
            pagesCount = arr[i];
        }
    }
    return studentCount;
}

/*
Algorithm Used : Brute Force (Linear Search on Answer)
Intuition : The range of pages for a student is max(arr) <= pages <= sum(arr). Check
for each value in this range if it is possible to give every student pages less than
or equal to it. The first answer we find where it is possible is the minimum pages.

Time Complexity : O((S - M + 1) * N)
Where N = arr.size(), M = max(arr), and S = sum(arr).

Aux. Space Req. : O(1)

Note : Accesses arr[0] before checking array size, so it fails on an empty array.
Assumes positive page counts without int sum overflow and students >= 1.
*/
int minPages1(vector<int> &arr, int students)
{
    int maxEle = arr[0];
    int sum = arr[0];
    int n = arr.size();

    // Impossible condition
    if (students > n)
        return -1;

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > maxEle)
        {
            maxEle = arr[i];
        }
        sum += arr[i];
    }

    for (int pages = maxEle; pages <= sum; pages++)
    {
        int studentsCount = countStudents(arr, pages);
        if (studentsCount <= students)
        {
            return pages;
        }
    }
    return -1;
}

/*
Algorithm Used : Binary Search on Answer
Intuition : Similar to brute force, the range of pages is [max(arr), sum(arr)], and we
use binary search to narrow down the range by increasing pages when more students are
needed and decreasing pages otherwise.

Time Complexity : O(N * log(S - M + 1))
Where N = arr.size(), M = max(arr), and S = sum(arr).

Aux. Space Req. : O(1)

Note : Accesses arr[0] before checking array size, so it fails on an empty array.
Assumes students >= 1 (if students <= 0, returns sum + 1 instead of -1) and positive
page counts without int sum overflow.
*/
int minPages2(vector<int> &arr, int students)
{
    int maxEle = arr[0];
    int sum = arr[0];
    int n = arr.size();

    // Impossible condition
    if (students > n)
        return -1;

    for (int i = 1; i < n; i++)
    {
        if (arr[i] > maxEle)
        {
            maxEle = arr[i];
        }
        sum += arr[i];
    }

    int low = maxEle, high = sum;

    while (low <= high)
    {
        int mid = (low + (high - low) / 2);

        int noOfStudents = countStudents(arr, mid);

        // less pages , more students so increase pages
        if (noOfStudents > students)
        {
            low = mid + 1;
        }

        // more pages , less students, so decrease pages
        else
        {
            high = mid - 1;
        }
    }

    return low;
}

int main()
{
    vector<int> arr = {15, 10, 19, 10, 5, 18, 7};
    display(arr);

    int students = 5;

    int minPages = minPages2(arr, students);

    cout << "The minimum of Maximum pages a student will get : " << minPages;

    return 0;
}