#include <stdio.h>
#include <stdbool.h>

#define MAX 100

bool dfsUndirected(int graph[MAX][MAX], int vertices, int curr, bool visited[], int parent) {
    visited[curr] = true;

    for (int i = 0; i < vertices; i++) {
        if (graph[curr][i] == 1) {
            if (!visited[i]) {
                if (dfsUndirected(graph, vertices, i, visited, curr))
                    return true;
            }
            else if (i != parent) {
                return true;
            }
        }
    }
    return false;
}

bool hasCycleUndirected(int graph[MAX][MAX], int vertices) {
    bool visited[MAX] = {false};

    for (int i = 0; i < vertices; i++) {
        if (!visited[i]) {
            if (dfsUndirected(graph, vertices, i, visited, -1))
                return true;
        }
    }
    return false;
}

int main() {
    int vertices = 4;
    int graph[MAX][MAX] = {
        {0, 1, 1, 0},
        {1, 0, 1, 1},
        {1, 1, 0, 0},
        {0, 1, 0, 0}
    };

    if (hasCycleUndirected(graph, vertices)) {
        printf("Cycle detected in the Undirected Graph!\n");
    } else {
        printf("No cycle found in the Undirected Graph.\n");
    }

    return 0;
}