#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>

#define INF 1000000000  // large value for infinity
int max_length = 1024;
int n_vertix, n_edge;

// Print shortest path recursively
void print_sp(int **prev, int start, int end) {
    if (start == end) {
        printf("%d", start);
        return;
    }
    if (prev[start][end] == -1) {
        return;  // no path
    }
    print_sp(prev, start, prev[start][end]);
    printf(" %d", end);
}

// Check if extra characters exist in input
bool if_string_extra(const char *input_str) {
    int i = 0;
    while (i == 0) {
        if (*input_str != '\0') {
            if (*input_str != ' ' && *input_str != '\t' && *input_str != '\n' && *input_str != '\r') {
                return true;
            }
            input_str = (const char *)(input_str + 1);
        } else {
            i = 1;
        }
    }
    return false;
}

int main(int argc,char *argv[]) {
    (void)argv;
    if (argc > 1) {
        fprintf(stderr, "Error: too many arguments\n");
        return 1;
    }

    char input_line[max_length];

    // Read first line
    if (fgets(input_line, max_length, stdin) == NULL) {
        fprintf(stderr, "Error: Empty input\n");
        return 1;
    }
    int len = strlen(input_line);
    if (len == max_length - 1 && input_line[len - 1] != '\n') {
        fprintf(stderr, "Error: length exceeded 1023 characters\n");
        return 1;
    }

    // Get the values of edges and vertices
    char *curr_pos = input_line;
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

    // Check values
    if (n_vertix <= 0 || n_edge < 0 || (n_vertix) * (n_vertix - 1) < n_edge) {
        fprintf(stderr, "Error: Invalid input format line 1\n");
        return 1;
    }

    // Dynamic memory allocation of matrices
    int **dist = malloc((n_vertix + 1) * sizeof(int *));
    int **prev = malloc((n_vertix + 1) * sizeof(int *));

    if (!dist || !prev) {
        fprintf(stderr, "Error: Memory error\n");
        return 1;
    }

    int i = 0;
    while (i <= n_vertix) {
        dist[i] = malloc((n_vertix + 1) * sizeof(int));
        prev[i] = malloc((n_vertix + 1) * sizeof(int));
        if (!dist[i] || !prev[i]) {
            fprintf(stderr, "Error: Memory error\n");
            return 1;
        }
        i++;
    }

    // Initialize matrices
    int j;
    i = 1;
    while (i <= n_vertix) {
        j = 1;
        while (j <= n_vertix) {
            if (i == j) {
                dist[i][j] = 0;
                prev[i][j] = i;
            } else {
                dist[i][j] = INF;
                prev[i][j] = -1;
            }
            j++;
        }
        i++;
    }

    // Read edges
    for (int j = 0; j < n_edge; j++) {
        if (fgets(input_line, max_length, stdin) == NULL) {
            fprintf(stderr, "Error: Empty input, missing edges\n");
            return 1;
        }

        int len = strlen(input_line);
        if (len == max_length - 1 && input_line[len - 1] != '\n') {
            fprintf(stderr, "Error: length exceeded 1023 characters\n");
            return 1;
        }

        char *curr_pos1 = input_line;
        char *next_pos1;
        long u = strtol(curr_pos1, &next_pos1, 10);
        if (curr_pos1 == next_pos1) {
            fprintf(stderr, "Error: Invalid input format at edge \n");
            return 1;
        }

        curr_pos1 = next_pos1;
        long v = strtol(curr_pos1, &next_pos1, 10);
        if (curr_pos1 == next_pos1) {
            fprintf(stderr, "Error: Invalid input format at edge \n");
            return 1;
        }

        curr_pos1 = next_pos1;
        long w = strtol(curr_pos1, &next_pos1, 10);
        if (curr_pos1 == next_pos1) {
            fprintf(stderr, "Error: Invalid input format at edge \n");
            return 1;
        }

        if (if_string_extra(next_pos1)) {
            fprintf(stderr, "Error: Invalid input format at \n");
            return 1;
        }

        // check vertices
        if (u <= 0 || u > n_vertix || v <= 0 || v > n_vertix) {
            fprintf(stderr, "Error: Vertex id out of range \n");
            int cl;
            for (cl = 0; cl <= n_vertix; cl++) {
                free(dist[cl]);
                free(prev[cl]);
            }
            free(dist);
            free(prev);
            return 1;
        }

        // set minimal edge
        if (dist[u][v] > w) {
            dist[u][v] = (int)w;
            prev[u][v] = (int)u;
        }
    }
    char check_line[max_length];
    while (fgets(check_line, max_length, stdin) != NULL) {
        if (if_string_extra(check_line)) {
            fprintf(stderr, "Error: Extra input after edges\n");
            int cl;
            for (cl = 0; cl <= n_vertix; cl++) {
                free(dist[cl]);
                free(prev[cl]);
            }
            free(dist);
            free(prev);
            return 1;
        }
    }

    // Floyd-Warshall
    int k;
    for (k = 1; k <= n_vertix; k++) {
        for (i = 1; i <= n_vertix; i++) {
            for (j = 1; j <= n_vertix; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    prev[i][j] = prev[k][j];
                }
            }
        }
    }

    // Check negative cycles
    i = 1;
    while (i <= n_vertix) {
        if (dist[i][i] < 0) {
            fprintf(stderr,"Error: Graph contains negative weight cycle\n");
            int cl;
            for (cl = 0; cl <= n_vertix; cl++) {
                free(dist[cl]);
                free(prev[cl]);
            }
            free(dist);
            free(prev);
            return 0;
        }
        i++;
    }

    // Print shortest paths
    for (i = 1; i <= n_vertix; i++) {
        for (j = 1; j <= n_vertix; j++) {
            if (i != j) {
                printf("%d %d ", i, j);
                if (dist[i][j] == INF) {
                    printf("length: inf path: none\n");
                } else {
                    printf("length: %d path: ", dist[i][j]);
                    print_sp(prev, i, j);
                    printf("\n");
                }
            }
        }
    }

    // Cleanup
    int cl;
    for (cl = 0; cl <= n_vertix; cl++) {
        free(dist[cl]);
        free(prev[cl]);
    }
    free(dist);
    free(prev);

    return 0;
}