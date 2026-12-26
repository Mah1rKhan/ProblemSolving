/*
Problem Description : Given a sorted M x N matrix and an integer target, determine
whether target exists in the matrix (return true if found, otherwise false).

for ex.
matrix =
1  2  3  4  5
6  7  8  8  9
10 10 10 11 12
13 13 14 15 15
target = 5

5 Found (returns true)

Note : Assumes a non-empty matrix (M >= 1, N >= 1); duplicate values may be present.
search1 works on any matrix, search2 requires each row to be sorted in non-decreasing
order, and search3 requires the matrix to be globally sorted in row-major non-decreasing
order (first element of each row >= last element of the previous row).
*/

#include <iostream>
using namespace std;

void display(vector<vector<int>> &matrix)
{
   for (auto row : matrix)
   {
      for (auto x : row)
      {
         cout << x << ' ';
      }
      cout << endl;
   }
   cout << endl;
}

/*
Algorithm Used : Brute Force (Nested Loops)
Intuition : Traverse through the whole matrix using nested loops and look for target.

Time Complexity : O(M * N)
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(1)

Note : Fails on an empty matrix (M == 0) because matrix[0] is accessed unconditionally.
*/

bool search1(vector<vector<int>> &matrix, int target)
{
   int m = matrix.size();
   int n = matrix[0].size();

   for (int i = 0; i < m; i++)
   {
      for (int j = 0; j < n; j++)
      {
         if (matrix[i][j] == target)
         {
            return true;
         }
      }
   }
   return false;
}

bool binarySearch(vector<int> &arr, int target)
{
   int low = 0, high = arr.size() - 1;

   while (low <= high)
   {
      int mid = (low + (high - low) / 2);

      if (arr[mid] == target)
      {
         return true;
      }

      else if (arr[mid] < target)
      {
         low = mid + 1;
      }
      else
      {
         high = mid - 1;
      }
   }
   return false;
}

/*
Algorithm Used : Row-wise Binary Search
Intuition : Traverse through all rows and perform binary search on each row to check
if target is present.

Time Complexity : O(M * log N)
Where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(1)

Note : Requires each row to be sorted in non-decreasing order. Fails on an empty matrix
(M == 0).
*/

bool search2(vector<vector<int>> &matrix, int target)
{
   int m = matrix.size();
   int n = matrix[0].size();

   for (int i = 0; i < m; i++)
   {
      bool result = binarySearch(matrix[i], target);

      if (result == true)
      {
         return result;
      }
   }
   return false;
}

/*
Algorithm Used : Binary Search (Row Range + Column Binary Search)
Intuition : Perform binary search over the rows: if the target hypothetically lies in
row mid's range (between its first and last elements), check whether it exists in that
row using binary search. If the target is greater than the last element of the row, it
should exist in later rows; else it should exist in previous rows.

Time Complexity : O(log(M * N))
O(log M + log N), where M is the number of rows and N is the number of columns.

Aux. Space Req. : O(1)

Note : Requires the matrix to be globally sorted in row-major non-decreasing order
(first element of each row >= last element of the previous row). Fails if M == 0 or
N == 0.
*/

bool search3(vector<vector<int>> &matrix, int target)
{
   int m = matrix.size();
   int n = matrix[0].size();
   int low = 0, high = m - 1;

   while (low <= high)
   {
      int mid = (low + (high - low) / 2);

      if (matrix[mid][0] <= target && target <= matrix[mid][n - 1])
      {
         bool result = binarySearch(matrix[mid], target);

         if (result == true)
         {
            return true;
         }
         else
         {
            return false;
         }
      }

      else if (target > matrix[mid][n - 1])
      {
         low = mid + 1;
      }
      else
      {
         high = mid - 1;
      }
   }
   return false;
}

int main()
{

   vector<vector<int>> matrix = {{1, 2, 3, 4, 5}, {6, 7, 8, 8, 9}, {10, 10, 10, 11, 12}, {13, 13, 14, 15, 15}};
   display(matrix);

   int target = 5;

   bool result = search3(matrix, target);

   if (result)
   {
      cout << target << " Found";
   }
   else
   {
      cout << target << " Not Found";
   }

   return 0;
}