Overview
This project implements two programs for computing shortest paths in directed weighted graphs:

bf : Bellman–Ford–based shortest path solver (single-source or all-pairs by repeated applications)

fw : Floyd–Warshall–based all-pairs shortest path solver

Both programs read a graph from standard input, support negative edge weights, and detect negative-weight cycles.

Part A — Bellman–Ford Implementation (bf)

Data Structures

Edge list:
struct Edge {
int a; // source vertex
int b; // destination vertex
int weight;
};
All edges are stored in a dynamically allocated array of size n_edge.

Distance array:
int *dist;
Stores the shortest-known distance from the current source vertex.

Predecessor array:
int *prev;
Stores the parent of each vertex on the shortest path so paths can be printed.

Algorithm
Single-source mode (./bf src):

Initialize distances to INF and dist[src] = 0.

Relax all edges V−1 times:
if dist[u] + w < dist[v]:
dist[v] = dist[u] + w
prev[v] = u

Run a final relaxation pass to detect negative-weight cycles.

Print shortest distances and paths for all vertices.

All-pairs mode (./bf):
Run Bellman–Ford once for each vertex as the source.
This yields total time complexity O(V * E).

Part B — Floyd–Warshall Implementation (fw)

Data Structures

Distance matrix:
int **dist;
dist[i][j] stores the shortest known distance from i to j.

Predecessor matrix:
int **prev;
prev[i][j] stores the predecessor of j on the shortest path from i.

Both matrices are dynamically allocated (n_vertix + 1 by n_vertix + 1).

Algorithm

Initialize:
dist[i][i] = 0
dist[u][v] = w for every edge
prev[u][v] = u

Run the Floyd–Warshall triple nested loop:
for k in 1..n:
for i in 1..n:
for j in 1..n:
if dist[i][k] + dist[k][j] < dist[i][j]:
dist[i][j] = dist[i][k] + dist[k][j]
prev[i][j] = prev[k][j]

Check negative cycles:
if dist[i][i] < 0 → negative cycle exists

Print distances and paths for all vertex pairs.

Time complexity: O(V^3).

Part C — Performance Measurement

The following measurements come from running the programs with the provided large input files. (Output was sent to /dev/null.)

Input 1:
bf: 0.031 s
fw: 0.020 s

Input 2:
bf: 10.361 s
fw: 6.605 s

Input 3:
bf: 11.457 s
fw: 6.619 s

Input 4:
bf: 2.284 s
fw: 6.318 s (detected negative cycle)

Performance Summary

Input 1: FW faster
Input 2: FW significantly faster
Input 3: FW significantly faster
Input 4: BF faster, but FW correctly detected a negative cycle

Conclusion:

Bellman–Ford is slower for all-pairs shortest paths because it must run once per source vertex.

Floyd–Warshall is consistently faster for large or dense graphs due to its cubic-time matrix computation.

Floyd–Warshall also provides automatic negative-cycle detection, while Bellman–Ford detects cycles only per source run.