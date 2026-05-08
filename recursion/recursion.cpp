/*
 * CS243: Data Structures and Algorithms — Lab 3: Recursion
 * Information Technology University, Lahore | Fall 2022
 * Muhammad Haider Mustafa | BSCS19032
 *
 * Implements factorial, array max, bubble sort, binary search,
 * palindrome check, and Fibonacci — each iteratively and recursively,
 * with complexity comparisons.
 */

#include <iostream>
#include <string>
using namespace std;

// ─── Factorial ────────────────────────────────────────────────────────────────

long long factorialIterative(int n) {
    long long result = 1;
    for (int i = 2; i <= n; i++) result *= i;
    return result;
}

// Recursive case: n! = n * (n-1)!   Base case: 0! = 1
long long factorialRecursive(int n) {
    if (n <= 1) return 1;
    return n * factorialRecursive(n - 1);
}

// ─── Max element in array ─────────────────────────────────────────────────────

int maxIterative(int arr[], int n) {
    int m = arr[0];
    for (int i = 1; i < n; i++)
        if (arr[i] > m) m = arr[i];
    return m;
}

// Splits the problem: max of rest, compare with first element
int maxRecursive(int arr[], int n) {
    if (n == 1) return arr[0];
    int rest = maxRecursive(arr + 1, n - 1);
    return arr[0] > rest ? arr[0] : rest;
}

// Complexity: both O(n) — recursion adds O(n) call-stack space

// ─── Bubble Sort ──────────────────────────────────────────────────────────────

void bubbleSortIterative(int arr[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
}

// One recursive call = one full pass; stops when nothing left to bubble
void bubbleSortRecursive(int arr[], int n) {
    if (n <= 1) return;
    for (int j = 0; j < n - 1; j++)
        if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
    bubbleSortRecursive(arr, n - 1);
}

// Complexity: same O(n²) for both — recursion does not improve time complexity

// ─── Binary Search ────────────────────────────────────────────────────────────

// Requires sorted array. Returns index or -1.
int binarySearchRecursive(int arr[], int low, int high, int target) {
    if (low > high) return -1;          // base: not found
    int mid = low + (high - low) / 2;
    if (arr[mid] == target) return mid;
    if (arr[mid] > target) return binarySearchRecursive(arr, low, mid - 1, target);
    return binarySearchRecursive(arr, mid + 1, high, target);
}

// Complexity: O(log n) — same as iterative; recursion depth is log n

// ─── Palindrome Number ────────────────────────────────────────────────────────

// Compare outer digits, recurse inward.
// E.g. 12321: compare digits at positions 0 and 4, then 1 and 3, etc.
bool isPalindromeHelper(int n, int divisor) {
    if (n / divisor == 0) return true;                   // single digit left
    int leftDigit  = n / divisor;                        // most significant
    int rightDigit = n % 10;                             // least significant
    if (leftDigit != rightDigit) return false;
    int stripped = (n % divisor) / 10;                   // remove both outer digits
    return isPalindromeHelper(stripped, divisor / 100);
}

bool isPalindrome(int n) {
    if (n < 0) return false;
    int divisor = 1;
    while (n / divisor >= 10) divisor *= 10;
    return isPalindromeHelper(n, divisor);
}

// ─── Fibonacci ────────────────────────────────────────────────────────────────

// Iterative: O(n) time, O(1) space
long long fibIterative(int n) {
    if (n <= 1) return n;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; i++) { long long c = a + b; a = b; b = c; }
    return b;
}

// Naive recursive: O(2^n) — doubles calls per step, impractical beyond ~40
long long fibRecursive(int n) {
    if (n <= 1) return n;
    return fibRecursive(n - 1) + fibRecursive(n - 2);
}

// Note from testing: int overflows at ~F(46); values for F(50), F(500) need
// arbitrary-precision or memoisation to avoid overflow and exponential time.

// ─── Driver ───────────────────────────────────────────────────────────────────

int main() {
    // Factorial
    cout << "5! iterative: " << factorialIterative(5) << "\n";
    cout << "5! recursive: " << factorialRecursive(5) << "\n";

    // Max
    int arr[] = {3, 7, 1, 9, 4};
    int n = 5;
    cout << "Max iterative: " << maxIterative(arr, n) << "\n";
    cout << "Max recursive: " << maxRecursive(arr, n) << "\n";

    // Bubble sort
    int arr2[] = {5, 2, 8, 1, 9};
    bubbleSortRecursive(arr2, 5);
    cout << "Sorted: ";
    for (int i = 0; i < 5; i++) cout << arr2[i] << " ";
    cout << "\n";

    // Binary search
    int sorted[] = {1, 3, 5, 7, 9, 11};
    cout << "Search 7: index " << binarySearchRecursive(sorted, 0, 5, 7) << "\n";

    // Palindrome
    cout << "12321 palindrome: " << (isPalindrome(12321) ? "yes" : "no") << "\n";
    cout << "1451  palindrome: " << (isPalindrome(1451)  ? "yes" : "no") << "\n";

    // Fibonacci
    cout << "fib(10) iterative: " << fibIterative(10) << "\n";
    cout << "fib(10) recursive: " << fibRecursive(10) << "\n";

    return 0;
}
