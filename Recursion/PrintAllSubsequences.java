/*
Problem Description : Given an integer array, generate and return all possible
subsequences (including the empty subsequence).

for ex.
arr = [1, 2, 3]

Subsequences :
1 2 3
1 2
1 3
1
2 3
2
3
(empty subsequence)

Note : Uses pick-before-not-pick recursion, so subsequences are generated in pick-first
order with the empty subsequence last (printed as a blank line by display). Treats
elements by index without deduplicating, so duplicate values in arr produce duplicate
subsequences. For an empty array (n = 0), returns a list containing one empty
subsequence; in main, negative n throws NegativeArraySizeException.
*/
import java.util.*;

public class PrintAllSubsequences {

    public static void display(int arr[]) {
        int n = arr.length;
        for (int i = 0; i < n; i++) {
            System.out.print(arr[i] + " ");
        }
        System.out.println();
    }

    public static void generate(int arr[], int ind,
            Vector<Vector<Integer>> subsequences,
            Vector<Integer> currentSubsequence) {

        if (ind == arr.length) {
            subsequences.add(new Vector<>(currentSubsequence));
            return;
        }

        // Pick condition
        currentSubsequence.add(arr[ind]);
        generate(arr, ind + 1, subsequences, currentSubsequence);

        // Not pick condition
        currentSubsequence.remove(currentSubsequence.size() - 1);
        generate(arr, ind + 1, subsequences, currentSubsequence);
    }

    /*
    Algorithm Used : Recursion and Backtracking (Pick / Not-Pick)
    Intuition : Use pick and not-pick recursively on all elements of the array: at
    each index, add the element to the current subsequence and recurse, then remove
    it and recurse again, storing a copy when reaching the end of the array.

    Time Complexity : O(N * 2^N)
    Where N is arr.length (explores 2^N subsequences, each taking up to O(N) time to
    copy into subsequences).

    Aux. Space Req. : O(N)
    For the recursion call stack and currentSubsequence vector (plus O(N * 2^N) for
    the returned subsequences list storing all 2^N subsequences).

    Note : Assumes arr is non-null. Does not deduplicate when arr contains repeated
    values.
    */
    public static Vector<Vector<Integer>> generateSubsequences(int arr[]) {
        Vector<Vector<Integer>> subsequences = new Vector<>();
        Vector<Integer> currentSubsequence = new Vector<>();
        generate(arr, 0, subsequences, currentSubsequence);

        return subsequences;
    }

    public static void display(Vector<Integer> subsequence) {
        for (Integer x : subsequence) {
            System.out.print(x + " ");
        }
        System.out.println();
    }

    public static void displayAll(Vector<Vector<Integer>> subsequences) {
        for (Vector<Integer> subsequence : subsequences) {
            display(subsequence);
        }
    }

    public static void main(String[] args) {
        Scanner input = new Scanner(System.in);
        System.out.print("How many elements are there? Enter here : ");
        int n = input.nextInt();
        int[] array = new int[n];

        System.out.print("Enter elements here : ");

        for (int i = 0; i < n; i++) {
            int ele = input.nextInt();
            array[i] = ele;
        }

        System.out.print("Array is : ");
        display(array);

        Vector<Vector<Integer>> subsequences = generateSubsequences(array);

        System.out.println("Subsequences are : ");

        displayAll(subsequences);

        input.close();

    }

}
