readme.txt

(1) Reflection on Part A – QuickSort Implementation

In Part A, I implemented a generic QuickSort algorithm that can sort arrays of any data type while also tracking the number of comparisons made during sorting. My main goal was not only to make the algorithm functionally correct but also flexible and modular, so that I could easily test how different pivot selection strategies affect the number of comparisons.

I began by writing the function `swap()`, which is responsible for exchanging two elements in memory regardless of their data type. I used `malloc()` to create a temporary buffer and `memcpy()` to copy the contents between elements. This approach allowed me to write a version of QuickSort that could later be used for integers, structures, or any custom data type, as long as a comparison function was provided. At first, I made sure that `swap()` correctly handled cases when the two pointers were the same or when the size was zero, because missing those details could lead to subtle bugs or memory errors.

The main logic of the sorting algorithm is handled in the function `helper()`. This recursive function performs the actual QuickSort process. Here, I made a deliberate design choice to separate the recursion from the main function so that I could reuse `helper()` for multiple pivot strategies without rewriting the sorting logic. Inside `helper()`, I implemented the four pivot selection strategies that were required: `FIRST`, `LAST`, `RANDOM`, and `MEDIANOF3`. For the random pivot, I used `rand() % nmemb` to pick a random index, and I called `srand(time(NULL))` once in the `quick()` function to ensure the random seed changes each time the program runs. The median-of-three pivot selection was the most complex part to implement, since I had to compare the first, middle, and last elements and select the one that is the median. I counted the number of comparisons made in each case to ensure that this more sophisticated pivot choice would still reflect its cost in the final output.

After selecting the pivot, I always moved it to the first position by calling `swap()`. This made the partitioning process more consistent, as the pivot would always be located at the start of the subarray. The partitioning loop in my code then compared each element against the pivot, incrementing `i` whenever an element smaller than the pivot was found, and swapping the two. Once the loop ended, I placed the pivot into its correct sorted position by another call to `swap()`. This structure kept the code both clean and logically clear.

I also kept track of the number of comparisons using the global variable `count`. For every recursive call, I added `(nmemb - 1)` to this counter, representing the comparisons made during partitioning. I paid special attention to reset `count` appropriately before each pivot test to make sure the measurements were accurate and comparable across runs.

The top-level function `quick()` acts as the main driver of the experiment. It first creates a copy of the input array using `memcpy()`, so that each pivot selection strategy starts with exactly the same data. Then it calls `helper()` four times — once for each pivot type — printing the number of comparisons each one required. For the RANDOM pivot, I ran the algorithm 10 times and averaged the comparison counts to account for variability caused by randomness. This design gave me a fair comparison between pivot strategies, allowing me to observe the differences in efficiency. I also took care to free all memory allocated with `malloc()` at the end of the program to avoid memory leaks.

Overall, implementing Part A gave me a deeper understanding of how pivot selection impacts the performance of QuickSort. The `MEDIANOF3` method, while slightly more complex, tends to balance the partitions better and reduces the number of recursive calls, whereas the `FIRST` and `LAST` methods can perform poorly when the data is already sorted. This experiment allowed me to explore those differences through code rather than theory.


(2) Reflection on Part B – Job Scheduling Algorithm

In Part B, I wrote a program that schedules a set of jobs so that the total fine incurred due to delays is minimized. Each job had two parameters: its duration (`length`) and its daily fine (`fine`). I represented each job using a `struct` called `Job`, containing its ID, length, and fine.

The first part of my program handles input: it reads the number of jobs and then takes the length and fine for each one. I dynamically allocated memory for the array of jobs using `malloc()`, since the number of jobs `n` is only known at runtime. After reading all inputs, I assigned each job an ID (from 1 to n) to maintain a clear job order.

The main logic of this program lies in the comparison function `InWeightOrder()`. This function defines how the jobs should be ordered when passed to `qsort()`. I implemented it based on the rule that jobs should be sorted in decreasing order of the ratio `Fi/Ki` (fine divided by duration). This ensures that jobs with higher penalties per day are completed earlier. To avoid using floating-point arithmetic, I used cross multiplication: comparing `pA->fine * pB->length` against `pB->fine * pA->length`. This trick allows the comparison to work correctly without precision errors. I also handled the case where two jobs have equal ratios — in that case, I ordered them based on their job IDs, so the output would remain consistent across runs.

After sorting, I printed the job IDs in the order they should be executed. This part of the code is simple but crucial for verifying correctness. Then I computed the total fine based on how long each job is delayed before starting. I used two variables: `days` (to keep track of the total time already spent on previous jobs) and `fines` (to accumulate the total fine). For each job, I increased `days` by the current job’s length and added the corresponding fine for the next job that had to wait. This part was interesting to test, as it directly reflects the effectiveness of the sorting order from `InWeightOrder()`.

When I tested my program with small inputs, I verified that it produced the same optimal order described in the problem statement and that the total fine decreased when I reordered jobs according to the fine/length ratio. For example, when I tested with jobs having high fines but short durations, the program always placed them earlier in the schedule, which confirmed that the algorithm was behaving as expected.

Finally, I added a small check for the special case when `n == 1`. In this situation, there’s only one job to do, so the total fine is zero. This condition prevents unnecessary calculations or incorrect output formatting.



(3) PROOF OF CORRECTNESS FOR THE JOB SCHEDULING ALGORITHM


PROBLEM STATEMENT

We have N jobs, where job i takes K_i days to complete and incurs a fine of 
F_i dollars per day if we start it late. We need to find the order of job 
execution that minimizes the total fine.

ALGORITHM
---------
The algorithm sorts jobs in ascending order by the ratio K_i/F_i (or 
equivalently, in descending order by F_i/K_i).

PROOF OF CORRECTNESS OF THE ALGORITHM:
The greedy algorithm that schedules jobs in ascending order of K_i/F_i 
produces an optimal schedule that minimizes the total fine.

PROOF BY EXCHANGE ARGUMENT:

CLAIM: If an optimal schedule has two adjacent jobs i and j where job i is 
scheduled before job j, and K_i/F_i > K_j/F_j, then we can swap these two 
jobs to obtain a schedule with equal or lower total fine.

PROOF OF CLAIM:

Let's consider two adjacent jobs i and j in a schedule, where: Job i starts at time t and Job i is executed before job j with K_i/F_i > K_j/F_j.

Case 1: Original order (i before j)
Job i starts at time t, completes at time t + K_i and Job i's fine contribution: F_i × t (penalty for starting late)
Job j starts at time t + K_i, completes at time t + K_i + K_j and Job j's fine contribution: F_j × (t + K_i)
Combined fine from jobs i and j: 
  F_i × t + F_j × (t + K_i) = F_i × t + F_j × t + F_j × K_i

Case 2: Swapped order (j before i)
Job j starts at time t, completes at time t + K_j and Job j's fine contribution: F_j × t
Job i starts at time t + K_j, completes at time t + K_j + K_i and Job i's fine contribution: F_i × (t + K_j)
Combined fine from jobs j and i: F_j × t + F_i × (t + K_j) = F_j × t + F_i × t + F_i × K_j

Difference = (Fine in Case 1) - (Fine in Case 2)
          = (F_i × t + F_j × t + F_j × K_i) - (F_j × t + F_i × t + F_i × K_j)
          = F_j × K_i - F_i × K_j

Since we assumed K_i/F_i > K_j/F_j, we can cross-multiply (both F_i and F_j 
are positive):

K_i × F_j > K_j × F_i

Therefore: F_j × K_i > F_i × K_j

This means: F_j × K_i - F_i × K_j > 0

CONCLUSION OF CLAIM: The fine in Case 1  is strictly greater 
than the fine in Case 2. Therefore, swapping improves the 
schedule. ∎

MAIN PROOF:

By contradiction: Suppose our greedy algorithm's solution S_greedy is not 
optimal, and there exists an optimal solution S_opt with a lower total fine.

Consider the leftmost position where S_greedy and S_opt differ. Let job i be 
scheduled at this position in S_greedy, and job j be scheduled at this 
position in S_opt.

Since S_greedy schedules jobs in ascending order of K/F ratio, and job i 
comes before job j in S_greedy's ordering, we know:
K_i/F_i ≤ K_j/F_j

Job i must appear somewhere later in S_opt (since we're at the leftmost 
difference point). We can trace through S_opt and find where job i is 
scheduled, and apply a series of adjacent swaps to move job i to its 
position in S_greedy.

By our claim above, each swap where we move a job with smaller K/F ratio 
earlier will reduce the total fine or keep it same.

After performing all necessary swaps to transform S_opt into S_greedy, we 
obtain a schedule with total fine ≤ the fine of S_opt.

But this contradicts our assumption that S_opt is strictly better than 
S_greedy.

Therefore, S_greedy must be optimal. ∎



