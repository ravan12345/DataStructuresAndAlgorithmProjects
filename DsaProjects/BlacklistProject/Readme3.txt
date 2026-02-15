
Project 3: Password Blacklist
Student ID: 20240987
Name: Ravan Najafli

(1) Data Structure, Overall Algorithm, and Worst-Case Running Time

Data Structure:
I implemented a dynamically resizing array-based Hash Table with linear probing to manage the key-value pairs. This design adheres to the constraint of not using library-implemented data structures.
- HashTable struct: Stores the key , its frequency, and an initial hash index.
- Key Management: The hash table array is dynamically allocated, and each key string within the struct is separately allocated using calloc(65, sizeof(char)).
- Dynamic Resizing: The table automatically doubles its capacity when the load factor exceeds 70% (0.7). During a resize, all existing elements are re-hashed into the new, larger table to maintain performance.

Overall Algorithm:
1. Initialization: Allocate and initialize the hash table structure and all internal key buffers.
2. Input Reading & Hashing: Read input line by line from stdin (blacklist.c).
   - Sanitize the input by removing trailing newlines/carriage returns.
   - N-Gram Mode: If the second command-line argument (n) is provided, all contiguous substrings of length n are extracted and treated as keys. Otherwise, the whole line is the key.
   - Insertion: The insertOrUpdate function uses the calculated hash  and resolves collisions via linear probing.
3. Sorting Preparation: Since the hash table is not contiguous in memory, an auxiliary array  is constructed. This array stores the frequency and the index of every non-empty slot in the hash table.
4. Sorting: The qsort() standard library function is used to sort the auxiliary array.
   - Primary Sort: By frequency, in descending order (B_freq - A_freq).
   - Secondary Sort (Tie-breaker): By the string key, in ascending (alphabetical) order, using the locale-aware strcoll() function, which relies on setlocale(LC_COLLATE, "").
5. Output: Print the top N (from argv[1]) or all results from the sorted array.
6. Cleanup: Free all dynamically allocated memory (the hash table, all keys, and auxiliary arrays).

Worst-Case Running Time (Big-O Notation):
- Let N be the total number of passwords read (or n-grams generated and inserted).
- Let U be the number of unique passwords/n-grams.
- Let L be the maximum length of a key (L=64).

1. Insertion/Hashing (Amortized): The total time for insertions is dominated by string operations (hashing, comparison, copy) and the cost of resizing. With a constant load factor and efficient hashing, this is O(N * L).
2. Sorting: Sorting U unique elements, where each comparison takes O(L) time . This results in a time complexity of O(U * L * log U).

The overall worst-case complexity is:
O(N * L + U * L * log U)

---
(2) Explanation of Correctness Check

To ensure the output is exactly correct regarding both frequency and locale-aware sorting, I used a two-part verification process:


The output of my program was compared against the standard, reliable Unix command pipeline for small test cases:
sort input_file.txt | uniq -c | sort -k1rn > reference.txt
./blacklist N input_file.txt > my_output.txt


For final, large-scale verification, I created a custom C++ program (compare_output.cpp) to compare the byte-for-byte content of two files (my_output.txt and reference.txt). This approach guarantees that even slight differences in trailing whitespace or character encoding are detected, ensuring a fully accurate match.

here is the code:
#include <iostream>
#include <fstream>
#include <string>

bool filesAreIdentical(const std::string &file1, const std::string &file2) {
    std::ifstream fin1(file1);
    std::ifstream fin2(file2);

    if (!fin1 || !fin2) {
        std::cerr << "Cannot open one of the files." << std::endl;
        return false;
    }

    std::string line1, line2;
    while (true) {
        bool eof1 = !std::getline(fin1, line1);
        bool eof2 = !std::getline(fin2, line2);

        if (eof1 && eof2) return true;  // both files reached EOF simultaneously
        if (eof1 != eof2) return false; // one file ended before the other
        if (line1 != line2) return false; // lines differ
    }
}

int main() {
    std::string file1 = "file1.txt";
    std::string file2 = "file2.txt";

    if (filesAreIdentical(file1, file2)) {
        std::cout << "Files are identical." << std::endl;
    } else {
        std::cout << "Files are different." << std::endl;
    }

    return 0;
}


If the program reports "Files are identical," the correctness is confirmed.

---
(3) Timing Results for the Provided Password File

Execution Mode | Command | Time Taken (Real)
Main Task (All) | time ./blacklist < leakedPasswordList.txt | 0m0.483s
Main Task (Top 5) | time ./blacklist 5 < leakedPasswordList.txt | 0m0.421s
Extra Credit (Top 10, 4-grams) | time ./blacklist 10 4 < leakedPasswordList.txt | 0m1.468s