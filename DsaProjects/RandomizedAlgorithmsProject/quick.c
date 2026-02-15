#include <stdio.h>
#include <stdlib.h>  // For malloc, free, rand
#include <string.h>  // For memcpy
#include <time.h>    // For srand, time
#include <math.h>
#include "quick.h"

int count = 0;  // Global counter for number of comparisons

// ------------------------------------------------------------
// swap: swaps two elements of arbitrary size
// ------------------------------------------------------------
void swap(void* arr_i, void* arr_j, size_t size) {
    if (size == 0) {
        return;
    }
    if (arr_i == arr_j) {
        return;
    }

    void* t = (void*)malloc(size);
    if (t == NULL) {
        return;
    }

    memcpy(t, arr_i, size);
    memcpy(arr_i, arr_j, size);
    memcpy(arr_j, t, size);
    free(t);
}

// ------------------------------------------------------------
// helper: recursive function implementing QuickSort
// ------------------------------------------------------------
void helper(void* base, size_t nmemb, size_t size,
            int (*compar)(const void*, const void*),
            enum pivotType t) {

    if (nmemb == 0 || nmemb == 1) {
        return;
    }

    void* pivot;

    // ------------------------
    // Choose pivot type
    // ------------------------
    if (t == FIRST) {
        pivot = (char*)base;  // First element
    } else if (t == LAST) {
        pivot = (char*)base + (nmemb - 1) * size;  // Last element
    } else if (t == RANDOM) {
        int r = rand() % nmemb;  // Random index
        pivot = (char*)base + (r)*size;
    } else if (t == MEDIANOF3) {
        // Median of 3 pivot selection
        if (nmemb == 2) {
            pivot = (char*)base;
        } else {
            void* first = (char*)base;
            void* last = (char*)base + (nmemb - 1) * size;
            void* middle = (char*)base + ((nmemb - 1) / 2) * size;

            // Compare first, middle, and last elements
            if (compar(first, middle) == 1) {
                if (compar(middle, last) == 1) {
                    pivot = middle;
                    count += 2;
                } else {
                    if (compar(first, last) == 1) {
                        pivot = last;
                    } else {
                        pivot = first;
                    }
                    count += 3;
                }
            } else {
                if (compar(first, last) == 1) {
                    pivot = first;
                    count += 2;
                } else {
                    if (compar(middle, last) == 1) {
                        pivot = last;
                    } else {
                        pivot = middle;
                    }
                    count += 3;
                }
            }
        }
    }

    // Move pivot to the first position
    swap(pivot, (char*)base, size);
    pivot = (char*)base;

    // ------------------------
    // Partitioning
    // ------------------------
    size_t i = 1;
    size_t j = 1;

    while (j < nmemb) {
        if (compar(pivot, (char*)base + j * size) == 1) {
            swap((char*)base + i * size, (char*)base + j * size, size);
            i++;
        }
        j++;
    }

    // Place pivot in correct position
    swap(pivot, (char*)base + (i - 1) * size, size);
    pivot = (char*)base + (i - 1) * size;

    // Update comparison count
    count += (nmemb - 1);

    // Recursive calls for subarrays
    helper((char*)base, i - 1, size, compar, t);
    helper((char*)base + (i) * size, nmemb - i, size, compar, t);
}

// ------------------------------------------------------------
// quick: main function that runs QuickSort with all pivot types
// ------------------------------------------------------------
void quick(void* base, size_t nmemb, size_t size,
           int (*compar)(const void*, const void*)) {

    srand(time(NULL));  // Seed RNG for random pivot

    // Make a backup copy of input array
    void* base_n = (void*)malloc(size * nmemb);
    for (size_t i = 0; i < nmemb; i++) {
        memcpy((char*)base_n + i * size, (char*)base + i * size, size);
    }

    // ------------------------
    // FIRST pivot
    // ------------------------
    helper(base, nmemb, size, compar, FIRST);
    printf("FIRST: %d\n", count);

    // ------------------------
    // LAST pivot
    // ------------------------
    void* base1 = (void*)malloc(size * nmemb);
    for (size_t i = 0; i < nmemb; i++) {
        memcpy((char*)base1 + i * size, (char*)base_n + i * size, size);
    }

    count = 0;
    helper(base1, nmemb, size, compar, LAST);
    printf("LAST: %d\n", count);

    // ------------------------
    // RANDOM pivot (average of 10 runs)
    // ------------------------
    count = 0;
    int sum = 0;

    for (int i = 0; i < 10; i++) {
        void* base_j = (void*)malloc(size * nmemb);
        for (size_t j = 0; j < nmemb; j++) {
            memcpy((char*)base_j + j * size, (char*)base_n + j * size, size);
        }

        helper(base_j, nmemb, size, compar, RANDOM);
        sum += count;
        count = 0;
        free(base_j);
    }

    count = sum / 10;  // Average
    printf("RANDOM: %d\n", count);

    // ------------------------
    // MEDIAN OF 3 pivot
    // ------------------------
    count = 0;
    void* base2 = (void*)malloc(size * nmemb);
    for (size_t i = 0; i < nmemb; i++) {
        memcpy((char*)base2 + i * size, (char*)base_n + i * size, size);
    }

    helper(base2, nmemb, size, compar, MEDIANOF3);
    printf("MEDIANOF3: %d\n", count);

    // Cleanup
    count = 0;
    free(base1);
    free(base2);
    free(base_n);
}