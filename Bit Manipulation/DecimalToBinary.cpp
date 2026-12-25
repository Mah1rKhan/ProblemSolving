/*
Problem Description : Given a positive decimal (base-10) integer n, convert it into its binary (base-2) representation
as a list of bits (0s and 1s) ordered from most significant bit to least significant bit.

for ex.
n = 31

binary = 1 1 1 1 1

Note : Only supports positive integers (n >= 1). Passing n <= 0 causes an infinite loop.
*/
#include <iostream>
#include <vector>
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
Algorithm Used : Repeated Division by 2 (Modulo Bit Extraction)
Time Complexity : O(log N), where N is the input decimal integer n
Aux. Space Req. : O(log N) for the returned vector of bits (O(1) extra excluding output)
Note : Only works for positive integers (n >= 1); fails with an infinite loop for n <= 0 because of the while (n != 1) condition.
*/
vector<int> decimalToBinary(int n)
{
    vector<int> result;

    while (n != 1)
    {
        if (n % 2 == 1)
        {
            result.push_back(1);
        }
        else
        {
            result.push_back(0);
        }

        n = n / 2;
    }
    result.push_back(1);
    reverse(result.begin(), result.end());
    return result;
}

int main()
{
    int n = 31;

    vector<int> result = decimalToBinary(n);
    display(result);

    return 0;
}