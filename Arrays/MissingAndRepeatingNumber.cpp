/*
Problem Description : Given an array of size N containing integers from 1 to N in any
order, where one number in [1, N] is missing and one number appears twice, find both
the missing and repeating numbers.

for ex.
arr = {3, 1, 2, 5, 3}

output :
Missing Number : 4
Repeating Number : 3 (returned as {4, 3})

Note : Elements are expected to be in the range [1, N] with exactly one missing
number and one duplicate occurring twice. Functions return {missing, repeating}
(missing at index 0, repeating at index 1).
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

/*
Algorithm Used : Brute Force (Nested Loops)
Intuition : For each number in range [1, N], find the frequency of the number using a
nested loop. If frequency = 2, the number is repeating; if frequency = 0, the number
is missing.

Time Complexity : O(N^2)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Returns -1 for any number not found if the input does not contain a valid
missing/repeating pair in [1, N].
*/

vector<int> findMissingAndRepeating1(vector<int> &arr)
{
    int n = arr.size();
    int missing = -1, repeating = -1;

    for (int i = 1; i <= n; i++)
    {
        int count = 0;
        for (int j = 0; j < n; j++)
        {
            if (arr[j] == i)
            {
                count++;
            }
            if (count == 2)
            {
                repeating = i;
                break;
            }
        }
        if (count == 0)
        {
            missing = i;
        }
        if (missing != -1 && repeating != -1)
        {
            break;
        }
    }
    return {missing, repeating};
}

/*
Algorithm Used : Hashing (Frequency Array)
Intuition : For each number in range [1, N], find the frequency of the number. Use a
frequency array (since we have fixed length and continuous values) to store the
frequencies instead of manually counting each number; if frequency = 2, the number is
repeating, and if frequency = 0, the number is missing.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(N)

Note : Assumes 1 <= arr[i] <= N (indexes freq[arr[i] - 1]) and that exactly one missing
and one repeating number exist; otherwise missing or repeating remains uninitialized.
*/

vector<int> findMissingAndRepeating2(vector<int> &arr)
{
    int n = arr.size();
    vector<int> freq(n, 0);
    int missing, repeating;
    for (int i = 0; i < n; i++)
    {
        freq[arr[i] - 1]++;
    }

    for (int i = 0; i < n; i++)
    {
        if (freq[i] == 0)
        {
            missing = i + 1;
        }
        if (freq[i] == 2)
        {
            repeating = i + 1;
        }
    }
    return {missing, repeating};
}

/*
Algorithm Used : Math (Sum and Sum of Squares Equations)
Intuition : Use two equations and the relation between them to find two variables:
(1) Sum of N natural numbers Sn = N * (N + 1) / 2
(2) Sum of squares of N natural numbers Sn2 = (N * (N + 1) * (2N + 1)) / 6
Comparing these expected sums with the actual array sums gives x - y and x + y, which
can be solved for the repeating number x and missing number y.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Uses 32-bit int for s2 and sn2, risking integer overflow for large N; also
divides by (s - sn), causing division by zero if s == sn (e.g., empty array or no
discrepancy).
*/

vector<int> findMissingAndRepeating3(vector<int> &arr)
{
    int n = arr.size();
    int s = 0;
    int sn = n * (n + 1) / 2;
    int s2 = 0;
    int sn2 = (n * (n + 1) * (2 * n + 1)) / 6;
    int x; // Repeating Number
    int y; // Missing Number

    for (int i = 0; i < n; i++)
    {
        s += arr[i];
        s2 += (arr[i] * arr[i]);
    }

    x = ((s - sn) + ((s2 - sn2) / (s - sn))) / 2;
    y = x - s + sn;

    return {y, x};
}

/*
Algorithm Used : Bit Manipulation (XOR Partitioning)
Intuition : XOR all array elements with numbers 1 to N to obtain missing ^ repeating.
Find a set bit in this XOR to separate both the array and [1, N] into two groups,
XOR each group to isolate the two candidate numbers, and count occurrences in the array
to identify which one is repeating.

Time Complexity : O(N)
Where N is the size of the array.

Aux. Space Req. : O(1)

Note : Assumes arr is non-empty and the missing and repeating numbers are distinct; if
xr == 0 (e.g., empty array or valid permutation), the while (1) loop runs infinitely.
*/

vector<int> findMissingAndRepeating4(vector<int> &arr)
{
    // steps
    // 1. xr1 = xor of all array element
    // 2. xr2 = xor of 1 to n
    // 3. xr3 = xor of xr1 and xr2
    // 4. bitNo = first set bit of xr3 (from right)
    // 5. zero = xor of elements from array and 1 to n in which the bitNo bit is set
    // 6. one = xor of elements from array and 1 to n in which the bitNo is not set
    // either zero or one is repeating number , the other one is missing number
    // 7. Iterate once again to find which one is repeating number from {zero, one}

    int xr = 0;
    int n = arr.size();

    for (int i = 0; i < n; i++)
    {
        xr = xr ^ arr[i];
        xr = xr ^ (i + 1);
    }

    int bitNo = 0;

    while (1)
    {
        if ((xr & (1 << bitNo)) != 0)
        {
            break;
        }
        bitNo++;
    }

    int zero = 0;
    int one = 0;

    for (int i = 0; i < n; i++)
    {
        // bitNo set
        if (((arr[i]) & (1 << bitNo)) != 0)
        {
            one = one ^ arr[i];
        }

        // bitNo not set
        else
        {
            zero = zero ^ arr[i];
        }
    }

    for (int i = 1; i <= n; i++)
    {
        // bitNo set
        if (((i) & (1 << bitNo)) != 0)
        {
            one = one ^ i;
        }

        // bitNo not set
        else
        {
            zero = zero ^ i;
        }
    }

    int count = 0;
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == zero)
        {
            count++;
        }
    }
    if (count == 2)
    {
        return {one, zero};
    }
    return {zero, one};
}

int main()
{
    vector<int> arr = {6, 5, 8, 7, 1, 4, 1, 3, 2};

    cout << "Array : ";
    display(arr);

    vector<int> missingAndRepeating = findMissingAndRepeating4(arr);

    cout << "Missing Number : " << missingAndRepeating[0] << endl;
    cout << "Repeating Number : " << missingAndRepeating[1] << endl;

    return 0;
}