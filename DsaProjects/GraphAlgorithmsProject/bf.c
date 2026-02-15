#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>

#define INF 1000000000  

typedef struct {
    int a;        // start vertex
    int b;        // end vertex
    int weight;   // edge weight
} Edge;

Edge *edge;
int n_vertix, n_edge;
int max_length = 1024;
int src = -1;  

// Backtracking of the shortes path
void print_sp(int *prev, int curr) {
    if (*(int*)((char*)prev + curr * sizeof(int)) == -1) {
        printf("%d", curr);
        return;
    }
    print_sp(prev, *(int*)((char*)prev + curr * sizeof(int)));
    printf(" %d", curr);
}

// Check if there are anything else other than numbers
bool if_string_extra(const char *input_str) {
    int i = 0;
    while(i == 0) {
        if (*input_str != '\0') {
            if (*input_str != ' ' && *input_str != '\t' && *input_str != '\n' && *input_str != '\r') {
                return true;  
            }
            input_str = (const char *)((const char *)input_str + 1);
        } else {
            i = 1;
        }
    }
    return false;
}

int main(int argc, char *argv[]) {
    char input_line[max_length];

    // Read first line 
    if (fgets((char*)input_line, max_length, stdin) == NULL) {
        fprintf(stderr, "Error: Empty input\n");
        return 1;
    }
    int len = strlen(input_line);
    if (len == max_length-1 && input_line[len-1] != '\n') {
        fprintf(stderr, "Error: length exceeded 1023 characters\n");
        return 1;
    }

    // Get the values of n_edge and n_vertix
    char *curr_pos = (char*)input_line;
    char *next_pos;
    long temp_n = strtol(curr_pos, &next_pos, 10);
    if (curr_pos == next_pos) { 
        fprintf(stderr, "Error: Invalid input format line 1\n"); 
        return 1; 
    }
    n_vertix = (int)temp_n;

    curr_pos = next_pos;
    long temp_m = strtol(curr_pos, &next_pos, 10);
    if (curr_pos == next_pos) { 
        fprintf(stderr, "Error: Invalid input format line 1\n"); 
        return 1; 
    }
    n_edge = (int)temp_m;

    if (if_string_extra(next_pos)) { 
        fprintf(stderr, "Error: Invalid input format line 1\n"); 
        return 1; 
    }

    // Check number of vertices and edges
    if (n_vertix <= 0 || n_edge < 0 || (n_vertix)*(n_vertix-1) < n_edge) {
        fprintf(stderr, "Error: Invalid input format line 1\n"); 
        return 1; 
    } 

    // Dynamoc memory for edges
    edge = (Edge *)malloc(n_edge * sizeof(Edge));
    if (!edge) {
        fprintf(stderr, "Error: Memory error\n");
        free(edge);
        return 1;
    }

    // Read all edges
    for (int j = 0; j < n_edge; j++) {
        if (fgets((char*)input_line, max_length, stdin) == NULL) {
            fprintf(stderr, "Error: Empty input, number of edges entered does not correspond to the number of lines\n");
            return 1;
        }
        int len = strlen(input_line);
        if (len == max_length-1 && input_line[len-1] != '\n') {
            fprintf(stderr, "Error: length exceeded 1023 characters\n");
            return 1;
        }

        char *curr_pos1 = (char*)input_line;
        char *next_pos1;
        long u = strtol((char*)curr_pos1, &next_pos1, 10);
        if (curr_pos1 == next_pos1) { 
            fprintf(stderr, "Error: Invalid input format at edge \n"); 
            return 1; 
        }

        curr_pos1 = next_pos1;
        long v = strtol((char*)curr_pos1, &next_pos1, 10);
        if (curr_pos1 == next_pos1) { 
            fprintf(stderr, "Error: Invalid input format at edge \n"); 
            return 1; 
        }

        curr_pos1 = next_pos1;
        long w = strtol((char*)curr_pos1, &next_pos1, 10);
        if (curr_pos1 == next_pos1) { 
            fprintf(stderr, "Error: Invalid input format at edge \n"); 
            return 1; 
        }

        if (if_string_extra(next_pos1)) { 
            fprintf(stderr, "Error: Invalid input format \n"); 
            return 1; 
        }

        // Check if  vertex are correct
        if (u <= 0 || u > n_vertix || v <= 0 || v > n_vertix) {
            fprintf(stderr, "Error: Vertex id out of range at line \n");
            free(edge);
            return 1;
        }

        // Store edge data
        (*(Edge*)((char*)edge + j * sizeof(Edge))).a = (int)u;
        (*(Edge*)((char*)edge + j * sizeof(Edge))).b = (int)v;
        (*(Edge*)((char*)edge + j * sizeof(Edge))).weight = (int)w;
    }

    // Check for extra lines after edges
    char check_line[max_length];
    while (fgets(check_line, max_length, stdin) != NULL) {
        if (if_string_extra(check_line)) {
            fprintf(stderr, "Error: Extra input after edges\n");
            free(edge);
            return 1;
        }
    }

    // case with a source  argument
    if (argc == 2) {
        char *end;
        src = strtol(argv[1], &end, 10);
        if (*end != '\0') {
            fprintf(stderr, "Error: Invalid argument\n");
            return 1;
        }
        if (src <= 0 || src > n_vertix) {
            fprintf(stderr, "Error: Invalid argument, source id is invalid\n");
            return 1;
        }

   
        int *dist = (int *)malloc((n_vertix + 1) * sizeof(int));
        int *prev = (int *)malloc((n_vertix + 1) * sizeof(int));
        if (!dist || !prev) {
            fprintf(stderr, "Error: Memory error\n");
            return 1;
        }

        // Initialize distances 
        int i = 1;
        while (i <= n_vertix) {
            dist[i] = INF;
            prev[i] = -1;
            i++;
        }
        dist[src] = 0;

        // Bellman-Ford 
        i = 1;
        while (i < n_vertix) {
            int some_ch = 0;
            int j = 0;
            while (j < n_edge) {
                int u = (*(Edge*)((char*)edge + j * sizeof(Edge))).a;
                int v = (*(Edge*)((char*)edge + j * sizeof(Edge))).b;
                int w = (*(Edge*)((char*)edge + j * sizeof(Edge))).weight;

                if (dist[u] != INF && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    prev[v] = u;
                    some_ch = 1;
                }
                j++;
            }
            if (!some_ch) break;
            i++;
        }

        // Check for negative-cost cycles
        int j = 0;
        while (j < n_edge) {
            int u = (*(Edge*)((char*)edge + j * sizeof(Edge))).a;
            int v = (*(Edge*)((char*)edge + j * sizeof(Edge))).b;
            int w = (*(Edge*)((char*)edge + j * sizeof(Edge))).weight;

            if (dist[u] != INF && dist[u] + w < dist[v]) {
                printf("Error: negative-cost cycle found\n");
                free(dist);
                free(prev);
                free(edge);
                exit(0);
            }
            j++;
        }

        // Print shortest paths
        i = 1;
        while (i <= n_vertix) {
            if (i != src) {
                printf("%d %d ", src, i);
                if (dist[i] == INF) {
                    printf("length: inf path: none\n");
                } else {
                    printf("length: %d path: ", dist[i]);
                    print_sp(prev, i);
                    printf("\n");
                }  
            }
            i++;
        }

        free(dist);
        free(prev);

    } else if (argc > 2) {
        fprintf(stderr, "Error: Too many arguments\n");
        return 1;
    } else {  //compute all pairs
        for (int vertix = 1; vertix <= n_vertix; vertix++) {
            int *dist = (int *)malloc((n_vertix + 1) * sizeof(int));
            int *prev = (int *)malloc((n_vertix + 1) * sizeof(int));
            if (!dist || !prev) {
                fprintf(stderr, "Error: Memory error\n");
                return 1;
            }

            // Initialize 
            int i = 1;
            while (i <= n_vertix) {
                dist[i] = INF;
                prev[i] = -1;
                i++;
            }
            dist[vertix] = 0;

            // Bellman-Ford 
            i = 1;
            while (i < n_vertix) {
                int some_ch = 0;
                int j = 0;
                while (j < n_edge) {
                    int u = (*(Edge*)((char*)edge + j * sizeof(Edge))).a;
                    int v = (*(Edge*)((char*)edge + j * sizeof(Edge))).b;
                    int w = (*(Edge*)((char*)edge + j * sizeof(Edge))).weight;

                    if (dist[u] != INF && dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        prev[v] = u;
                        some_ch = 1;
                    }
                    j++;
                }
                if (!some_ch) break;
                i++;
            }

            // Check for negative-cost cycles
            int j = 0;
            while (j < n_edge) {
                int u = (*(Edge*)((char*)edge + j * sizeof(Edge))).a;
                int v = (*(Edge*)((char*)edge + j * sizeof(Edge))).b;
                int w = (*(Edge*)((char*)edge + j * sizeof(Edge))).weight;

                if (dist[u] != INF && dist[u] + w < dist[v]) {
                    printf("Error: Graph contains negative weight cycle\n");
                    free(dist);
                    free(prev);
                    free(edge);
                    exit(0);
                }
                j++;
            }

            // Print shortest paths
            i = 1;
            while (i <= n_vertix) {
                if (i != vertix) {
                    printf("%d %d ", vertix, i);
                    if (dist[i] == INF) {
                        printf("length: inf path: none\n");
                    } else {
                        printf("length: %d path: ", dist[i]);
                        print_sp(prev, i);
                        printf("\n");
                    }
                }
                i++;
            }

            free(dist);
            free(prev);
        }
    }

    free(edge);
    return 0;
}
