
#include <stdio.h>    // For standard I/O (printf, fgets, FILE, etc.)
#include <stdlib.h>   // For memory allocation (malloc, calloc, free), string to int (atoi), and qsort
#include <stdbool.h>  // For using the 'bool' type (true, false)
#include <string.h>   // For string functions (strcspn, snprintf, strcoll)
#include <locale.h>   // For setlocale (to enable locale-specific string comparison)



// 'length' tracks the number of unique keys currently in the hash table.
int length = 0;
// 'CAPACITY' is the current size of the hash table array. It will be doubled when resizing.
int CAPACITY = 100000;

// --- Struct Definitions ---

// 'HashTable' struct defines a single entry in our hash table.
typedef struct {
    int id;           // The index (hash) of this entry.
    char *key;        // The string (password or substring). Max length 64 + 1 for null.
    int frequency;    // The count of how many times this key has been seen.
} HashTable;

// 'current_table' is a global pointer used by the qsort comparator.
static HashTable *current_table = NULL;

// 'Arr' struct is used to create a sortable array.
typedef struct {
    int index;
    int frequency;
} Arr;



// 
// @brief Custom string length function with a hard limit of 64 characters.
// @param s The input string.
// @return The length of the string, or 64, whichever is smaller.
//  
int my_strlen(char *s) {
    int len = 0;
    // Stop counting at 64 chars or the null terminator
    while (len < 64 && s[len] != '\0') {
        len++;
    }
    return len;
}


//   @brief Custom string comparison function, limited to 64 characters.
//   @param s1 First string.
//   @param s2 Second string.
//   @return true if the strings are identical (up to 64 chars), false otherwise.
 
bool isSame(char *s1, char *s2){
    if (s1 == NULL || s2 == NULL) return false;

    int i = 0;
    while (i < 64) { // max string length is 64
        unsigned char c1 = (unsigned char)s1[i];
        unsigned char c2 = (unsigned char)s2[i];

        if (c1 != c2) return false; // Mismatch found
        if (c1 == '\0') return true;  // End of both strings (and they matched)
        i++;
    }
    
    // If we exit the loop, it means both strings were identical for 64 chars
    return true;
}

// --- Hash Table Functions ---


//   @brief Calculates a hash value for a string using a polynomial rolling hash.
//   @param s The input string to hash.
//   @return An integer hash value between 0 and (CAPACITY - 1).
 
int hashFunc(char *s) {
    long long p = 1;
    long long sum = 0;
    int M = CAPACITY; // Use current global capacity
    int len = my_strlen(s);

    for (int i = 0; i < len; i++) {
        // Process string in reverse for the hash
        int ascii_value = (int)(unsigned char)s[len - i - 1];
        sum = (sum + (p * ascii_value)) % M;
        p = (p * 31) % M;
    }
    return (int)sum;
}


//  @brief Checks if a slot in the hash table is empty.
//  An empty slot is defined as one where the key is an empty string
//  (i.e., its first character is the null terminator).
//  @param m The hash table.
//  @param r The index (row) to check.
//  @return true if the slot is empty, false otherwise.
 
bool isEmpty(HashTable *m, int r) {
    return (m[r].key[0] == '\0');
}

// 
//   @brief Inserts a new key or updates the frequency of an existing key.
//   Uses linear probing to resolve collisions.
//   @param m The hash table.
//   @param s The string (key) to insert or update.
//  
void insertOrUpdate(HashTable *m, char *s) {
    int h = hashFunc(s);
    
    // --- 1. Check the ideal slot (at the hash index) ---
    
    // If the ideal slot is empty, insert the new key here.
    if (isEmpty(m, h)) {
        snprintf(m[h].key, 65, "%s", s); // Copy string (max 64 chars)
        m[h].frequency = 1;
        m[h].id = h;
        length++; // Increment count of *unique* keys
        return;
    }
    
    // If the key in the ideal slot matches, just increment its frequency.
    if (isSame(m[h].key, s)) {
        m[h].frequency++;
        return;
    }
    
    // --- 2. Collision detected! Use linear probing. ---
    // Start probing from the next slot (h + 1).
    for (int i = 1; i < CAPACITY; i++) {
        int r = (h + i) % CAPACITY; // Wrap around the table
        
        // Found an empty slot during probing. Insert the new key here.
        if (isEmpty(m, r)) {
            snprintf(m[r].key, 65, "%s", s);
            m[r].frequency = 1;
            m[r].id = r;
            length++;
            return;
        }
        
        // Found the key in a different slot (due to a previous collision).
        // Increment its frequency.
        if (isSame(m[r].key, s)) {
            m[r].frequency++;
            return;
        }
    }
    // Note: This code assumes the table will never get 100% full.
    // The resize logic (at 70% load factor) should prevent this.
}

// 
//   @brief Resizes the hash table to double its current capacity.
//   This function allocates a new, larger table and re-hashes all
//   existing entries from the old table into the new one.
//   @param m The *old* hash table.
//   @return A pointer to the *new* resized hash table, or NULL on failure.
//  
HashTable *resize(HashTable *m) {
    int old_capacity = CAPACITY;
    CAPACITY = 2 * CAPACITY; // Double the global capacity
    
    // Allocate memory for the new table (array of HashTable structs)
    HashTable *new_table = calloc(CAPACITY, sizeof(HashTable));
    if (new_table == NULL) {
        fprintf(stderr, "memory allocation failed\n");
        CAPACITY = old_capacity; // Revert capacity on failure
        return NULL;
    }
    
    // Allocate memory for the 'key' string inside each struct
    for (int i = 0; i < CAPACITY; ++i) {
        new_table[i].key = calloc(65, sizeof(char)); // 64 chars + null
        if (new_table[i].key == NULL) {
            fprintf(stderr, "memory allocation failed\n");
            // Cleanup: free all previously allocated keys and the table
            for (int j = 0; j < i; j++) {
                free(new_table[j].key);
            }
            free(new_table);
            CAPACITY = old_capacity; // Revert capacity
            return NULL;
        }
    }
    
    // Rehash all entries from the old table into the new one

    length = 0; // Reset unique key count, will be recalculated by insertOrUpdate
    
    for (int i = 0; i < old_capacity; i++) {
        // If the slot in the old table was not empty...
        if (m[i].key != NULL && m[i].key[0] != '\0') {
            // ...re-insert it into the new table.
            // We must call insertOrUpdate 'frequency' times to correctly
            // rebuild the frequency count in the new table.
            for (int k = 0; k < m[i].frequency; k++) {
                // insertOrUpdate will use the new (larger) global 'CAPACITY'
                insertOrUpdate(new_table, m[i].key);
            }
        }
    }
    
    // Free the old table and its keys
    for (int i = 0; i < old_capacity; i++) {
        free(m[i].key);
    }
    free(m);
    
    return new_table; // Return the pointer to the new table
}

// --- Sorting Functions ---

// 
//   @brief The qsort comparator function.
//   Sorts primarily by frequency (descending).
//   If frequencies are tied, sorts secondarily by key (string)
//   using locale-aware string comparison (ascending).
// 
int compareFrequency(const void *a, const void *b) {
    Arr *A = (Arr *)a;
    Arr *B = (Arr *)b;
    
    // Primary sort: Frequency (descending)
    if (B->frequency != A->frequency){
        return B->frequency - A->frequency;
    }

    // Secondary sort (on tie): String (locale-aware, ascending)
    // Uses the global 'current_table' to access the keys.
    return strcoll(current_table[A->index].key, current_table[B->index].key);
}

// 
//   @brief A "factory" function that sets the global 'current_table' pointer
//   and returns a function pointer to the actual comparator.
//   @param m The hash table that the comparator needs to access.
//   @return A function pointer to compareFrequency.
//  
int (*makeComparator(HashTable *m))(const void *, const void *) {
    current_table = m;
    return compareFrequency;
}

// --- Main Execution ---

int main(int argc, char *argv[]) {
    // Set the locale for string comparison (e.g., for 'strcoll')
    // "" uses the system's default locale.
    setlocale(LC_COLLATE, "");
    

    HashTable *m;
    
    // --- 1. Initialize Hash Table ---
    m = calloc(CAPACITY, sizeof(HashTable));
    if (m == NULL) {
        fprintf(stderr, "memory allocation failed\n");
        return -1;
    }
    
    // Allocate memory for each key in the hash table
    for (int i = 0; i < CAPACITY; ++i) {
        m[i].key = calloc(65, sizeof(char));
        if (m[i].key == NULL) {
            fprintf(stderr, "memory allocation failed\n");
            // Cleanup on failure
            for (int k = 0; k < i; k++) {
                free(m[k].key);
            }
            free(m);
            return -1;
        }
    }
    
    // --- 2. Parse Command-Line Arguments ---
    int ngram_length = 0;
    if (argc >= 3) {
        // If 2+ args are given (e.g., ./blacklist 10 4)
        // the 2nd arg (argv[2]) is the n-gram length.
        ngram_length = atoi(argv[2]);
        if (ngram_length <= 0) {
            fprintf(stderr, "Invalid substring length\n");
            return -1;
        }
    }
    
    // --- 3. Read Input and Populate Hash Table ---
    char line[65]; // Buffer to read lines from stdin
    
    // Read one line at a time, up to 64 chars + newline
    while (fgets(line, sizeof(line), stdin) != NULL) {
        
        // --- Sanitize the input line ---
        // Remove ONLY the trailing newline (keep other whitespace!)
        int len = my_strlen(line);
        if (len > 0 && line[len-1] == '\n') {
            line[len-1] = '\0';
            len--;
        }
        // Also remove carriage return if present (for Windows files)
        if (len > 0 && line[len-1] == '\r') {
            line[len-1] = '\0';
            len--;
        }
        
        // Skip completely empty lines
        if (len == 0) continue;
        
        // Copy to a clean buffer (j) to ensure it's null-terminated at 64 chars
        char j[65];
        snprintf(j, 65, "%s", line);
        
        // --- Check Load Factor and Resize if Needed ---
        double x = (double)length / CAPACITY;
        if (x > 0.7) { // Load factor > 70%
            HashTable *new_table = resize(m);
            if (new_table == NULL) {
                // Resize failed (out of memory)
                fprintf(stderr, "resize failed\n");
                // Free all memory before exiting
                for (int i = 0; i < CAPACITY; i++) {
                    free(m[i].key);
                }
                free(m);
                return -1;
            }
            m = new_table; // Point 'm' to the new, larger table
        }
        
        // --- Insert into Hash Table ---
        if (ngram_length > 0) {
            // N-gram (Extra Credit) mode
            int len = my_strlen(j);
            if (len >= ngram_length) {
                char sub[65];
                for (int start = 0; start <= len - ngram_length; start++) {
                    // Create the n-gram substring
                    snprintf(sub, ngram_length + 1, "%s", j + start);
                    sub[ngram_length] = '\0';
                    // Insert/update the substring
                    insertOrUpdate(m, sub);
                }
            }
        } else {
            // Whole password (Main Task) mode
            insertOrUpdate(m, j);
        }
    } // --- End of input loop ---

    // Handle case where no data was read
    if (length == 0) {
        fprintf(stderr, "no input inserted\n");
        // Cleanup
        for (int i = 0; i < CAPACITY; i++) {
            free(m[i].key);
        }
        free(m);
        return -1;
    }
    
    // --- 4. Prepare for Sorting ---
    
    // We can't sort the hash table directly.
    // First, collect the *indices* of all non-empty slots.
    int *Arr_index = malloc(length * sizeof(int));
    if (Arr_index == NULL) {
        fprintf(stderr, "memory allocation failed for Arr_index\n");
        // Cleanup
        for (int i = 0; i < CAPACITY; i++) {
            free(m[i].key);
        }
        free(m);
        return -1;
    }
    
    // Populate the index array
    int k = 0;
    for (int i = 0; i < CAPACITY && k < length; i++) {
        if (!isEmpty(m, i)) {
            Arr_index[k] = i;
            k++;
        }
    }
    
    // Now, create the final array that will be sorted.
    Arr *arr = malloc(sizeof(Arr) * length);
    if (arr == NULL) {
        fprintf(stderr, "memory allocation failed for arr\n");
        // Cleanup
        free(Arr_index);
        for (int i = 0; i < CAPACITY; i++) {
            free(m[i].key);
        }
        free(m);
        return -1;
    }
    
    // Populate the sortable array with frequencies and indices
    for (int i = 0; i < length; i++) {
        arr[i].frequency = m[Arr_index[i]].frequency;
        arr[i].index = Arr_index[i];
    }

    // --- 5. Sort the Data ---
    
    // Get the comparator function (which now knows about our hash table 'm')
    int (*cmp)(const void *, const void *) = makeComparator(m);
    
    // Sort the 'arr'
    qsort(arr, length, sizeof(Arr), cmp);

    
    // --- 6. Output Results ---
    
    if (argc < 2) {
        // No arguments (e.g., ./blacklist) -> print all
        printf("The most %d commonly occurring passwords are:\n",length);
        for (int i = 0; i < length; i++) {
            printf("%d %s\n", m[arr[i].index].frequency, m[arr[i].index].key);
        }
    } else if (argc == 2) {
        // One argument (e.g., ./blacklist 10) -> print top N
        int n = atoi(argv[1]);
        if (n > length) {
            n = length; // Don't print more than we have
        }
        printf("The most %d commonly occurring passwords are:\n",n);
        for (int i = 0; i < n; i++) {
            printf("%d %s\n", m[arr[i].index].frequency, m[arr[i].index].key);
        }
    } else {
        // Two+ arguments (e.g., ./blacklist 10 4) -> print top N (n-gram case)
        int n = atoi(argv[1]);
        if (n > length) {
            n = length;
        }
        printf("The %d most commonly occurring %d character substrings are:\n", n, ngram_length);
        for (int i = 0; i < n; i++) {
            printf("%d %s\n", m[arr[i].index].frequency, m[arr[i].index].key);
        }
    }
    
    // --- 7. Cleanup All Allocated Memory ---
    
    free(Arr_index); // Free the index array
    free(arr);       // Free the sortable array
    
    // Free the hash table and all its internal keys
    for (int i = 0; i < CAPACITY; i++) {
        free(m[i].key);
    }
    free(m);
    
    return 0; // Success
}





