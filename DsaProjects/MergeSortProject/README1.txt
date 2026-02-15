1. How my standard msort() works (Part A)
----------------------------------------
My implementation of MergeSort follows the classical divide-and-conquer approach, with a recursive
structure similar to qsort().

- The array is recursively split into two halves (A and B).
- Each half is sorted recursively.
- A merge step combines the two sorted halves into a new buffer C.
- The merged result is copied back into the original array (base).
- Memory (A, B, C) is freed after use.

Edge cases are handled at the top: if the array has size 0 or 1, the function returns immediately.
The implementation is stable (equal elements keep their order) and correct for arbitrary types.


2. Optimizations for Part B
---------------------------
To improve performance for the two scenarios (short lists and nearly sorted lists), I extended my
MergeSort with the following optimizations:

1) Insertion sort for short lists
   - MergeSort has recursion and memory allocation overhead, which is wasteful for very small arrays.
   - For lists with length <= threshold, my implementation switches to insertion sort.
   - Insertion sort has O(n^2) complexity, but on very small inputs it is faster in practice due to
     lower overhead.

2) Skip merge if already sorted
   - Before merging, I check whether the maximum element of the left half <= the minimum element of
     the right half.
   - If true, the two halves are already in order, so I just concatenate them without merging.
   - This greatly improves performance on nearly sorted lists.


3. Benchmark results
--------------------
I ran experiments using the provided test_opt.c program and bash scripts. Times shown are "real"
wall-clock time.

(A) Random lists, length = 10,000, 100 runs:
- MergeSort: 0.80 seconds
- InsertionSort: 14.5 seconds

(B) Random lists, length = 50, 1000 runs:
- MergeSort: 2.53 seconds
- InsertionSort: 2.60 seconds

(C) Random lists, length = 30, 1000 runs:
- MergeSort: 2.47–2.56 seconds
- InsertionSort: 2.40–2.64 seconds

(D) Random lists, length = 20, 1000 runs:
- MergeSort: 2.56 seconds
- InsertionSort: 2.39 seconds

(E) Almost sorted lists, length = 10,000, 100 runs:
- MergeSort: 9.39 seconds
- InsertionSort: 7.91 seconds

(F) Almost sorted lists, length = 5,000, 100 runs:
- MergeSort: 0.80 seconds
- InsertionSort: 0.71 seconds

(G) Almost sorted lists, length = 50, 10000 runs:
- MergeSort: ~52.9 seconds
- InsertionSort: ~50.5 seconds

(H) Almost sorted lists, length = 20–30, 1000 runs:
- Both MergeSort and InsertionSort ~2.9 seconds


4. Threshold choice
-------------------
From the results:

- For random lists >= 50 elements, MergeSort is faster.
- For random lists <= 30 elements, insertion sort is equal or slightly faster.
- For almost sorted lists, insertion sort is competitive even at larger sizes.
- The crossover point is consistently around 30–32 elements.

Therefore, I chose a threshold = 32.

This value balances the trade-off:
- For small random lists, insertion sort avoids recursion overhead.
- For large random lists, MergeSort is much faster.
- For nearly sorted lists, insertion sort is competitive or slightly better.


