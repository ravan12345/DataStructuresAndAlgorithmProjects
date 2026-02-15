#include <stdlib.h> // Standard library (malloc, free)
#include <string.h> // For memcpy

// MergeSort implementation with optimization for already sorted halves.
// Arguments are identical to qsort():
//  - base: pointer to array
//  - nmemb: number of elements in array
//  - size: size (in bytes) of each element
//  - compar: pointer to comparison function (like qsort)
void msort(void* base, size_t nmemb, size_t size, int (*compar)(const void *, const void *))
{   
    // Handle invalid or trivial cases
    if (!base || nmemb == 0 || size == 0) {
        return; // Nothing to do
    }
    if (nmemb == 1) {
        return; // Single element is already sorted
    }

    // Split the array into two halves
    size_t nmembA = nmemb / 2;
    size_t nmembB = nmemb - nmembA;

    // Allocate memory for left half (A) and right half (B)
    void *A = (void*)malloc(size * nmembA);
    void *B = (void*)malloc(size * nmembB);

    // Copy first half of base into A
    for (size_t k = 0; k < nmembA; k++) {
        memcpy((char*)A + k * size, (char*)base + k * size, size);
    }
    // Copy second half of base into B
    for (size_t k = 0; k < nmembB; k++) {
        memcpy((char*)B + k * size, (char*)base + (k + nmembA) * size, size);
    }

    // Recursively sort both halves
    msort(A, nmembA, size, compar);
    msort(B, nmembB, size, compar);

    // Allocate buffer for merged array
    void *C = (void*) malloc((nmembB + nmembA) * size);

    // Optimization: check if merging is unnecessary
    // If the last element of A <= first element of B,
    // then the two halves are already in correct order.
    if (compar((char*)A + (nmembA - 1) * size, (char*)B) <= 0) {
        // Just concatenate A and B into C
        memcpy((char*)C, A, nmembA * size);
        memcpy((char*)C + nmembA * size, B, nmembB * size);

        // Copy merged result back to base
        memcpy(base, C, nmemb * size);

    free(A);
    free(B);
    free(C);
        return;
    }

    // Otherwise, perform normal merge
    size_t i = 0; // index for A
    size_t j = 0; // index for B
    for (size_t k = 0; k < nmembA + nmembB; k++) {
        void* Ai = (char*)A + i * size;
        void* Bj = (char*)B + j * size;
        void* Ck = (char*)C + k * size;

        if (i == nmembA) { // A exhausted
            memcpy(Ck, Bj, size);
            j++;
        } else if (j == nmembB) { // B exhausted
            memcpy(Ck, Ai, size);
            i++;
        } else if (compar(Ai, Bj) <= 0) { // Take from A
            memcpy(Ck, Ai, size);
            i++;
        } else { // Take from B
            memcpy(Ck, Bj, size);
            j++;
        }
    }

    // Copy merged result back into base
    memcpy(base, C, size * nmemb);

    // Free temporary buffers
    free(A);
    free(B);
    free(C);
}

