/*
Problem Description : Given a positive integer N, find and return all positive factors
(divisors) of N.

for ex.
N = 36

Factors : 1 36 2 18 3 12 4 9 6

Note : Factors are returned in paired discovery order (i and N / i), not in sorted
order. Returns an empty list if N <= 0.
*/
#include <iostream>
// #include <cmath>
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
Algorithm Used : Divisor Pair Enumeration up to sqrt(N)
Intuition : Divisors of n always come in pairs (i, n / i), where at least one divisor
in each pair is <= sqrt(n). Iterate i from 1 to sqrt(n); whenever n % i == 0, add i
to factors, and also add n / i if n / i != i to avoid duplicates for perfect squares.

Time Complexity : O(sqrt(N))
Where N is the input integer.

Aux. Space Req. : O(K)
For the returned factors vector, where K is the number of divisors of N
(K <= 2 * sqrt(N); O(1) extra excluding output).

Note : Returns factors in (i, n / i) pair order rather than sorted order. Returns an
empty vector for n <= 0 (sqrt(n) is 0 for n == 0 and NaN for n < 0).
*/
vector<int> findFactors(int n)
{
    vector<int> factors;

    for (int i = 1; i <= sqrt(n); i++)
    {
        if (n % i == 0)
        {
            factors.push_back(i);
            if (n / i != i)
            {
                factors.push_back(n / i);
            }
        }
    }
    return factors;
}

int main()
{
    int n = 36;

    vector<int> factors = findFactors(n);

    cout << "Factors of " << n << " are : ";
    display(factors);

    return 0;
}