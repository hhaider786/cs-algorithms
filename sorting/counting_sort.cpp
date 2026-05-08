/*
 * CS243: Data Structures and Algorithms — Lab 5 Q3: Counting Sort
 * Information Technology University, Lahore | Fall 2022
 * Muhammad Haider Mustafa | BSCS19032
 *
 * Lab asked us to implement an unlabelled algorithm from pseudocode,
 * run it on a 10-element array, and identify what it does.
 * Conclusion: it is Counting Sort — O(n + k) time where k = max value.
 *
 * Algorithm steps:
 *  1. Find max element.
 *  2. Build a count array of length max+1, initialised to 0.
 *  3. Count occurrences of each value.
 *  4. Convert count array to cumulative (prefix sum).
 *  5. Place each input element into output using cumulative count as index;
 *     decrement that count after each placement.
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<int> countingSort(const vector<int>& input) {
    if (input.empty()) return {};

    int maxVal = *max_element(input.begin(), input.end());

    // Step 2-3: count occurrences
    vector<int> count(maxVal + 1, 0);
    for (int x : input) count[x]++;

    // Step 4: cumulative prefix sums
    for (int i = 1; i <= maxVal; i++) count[i] += count[i - 1];

    // Step 5: build output in reverse to preserve stability
    vector<int> output(input.size());
    for (int i = (int)input.size() - 1; i >= 0; i--) {
        output[count[input[i]] - 1] = input[i];
        count[input[i]]--;
    }
    return output;
}

// ─── Driver ───────────────────────────────────────────────────────────────────

int main() {
    vector<int> arr = {4, 2, 2, 8, 3, 3, 1, 7, 5, 6};

    cout << "Input:  ";
    for (int x : arr) cout << x << " ";
    cout << "\n";

    vector<int> sorted = countingSort(arr);

    cout << "Output: ";
    for (int x : sorted) cout << x << " ";
    cout << "\n";

    // Complexity analysis (from lab report):
    // Time:  O(n + k) where k = max element value
    //        Finding max: O(n), counting: O(n), prefix sum: O(k), output: O(n)
    // Space: O(n + k) for count and output arrays
    // Not comparison-based => can beat the O(n log n) lower bound when k = O(n)

    return 0;
}
