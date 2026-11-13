#include <stdio.h>
#include <limits.h>

#define MAX 100
#define INF 9999

void findMinMaxDegree(int graph[MAX][MAX], int vertices) {
    int minDegree = INT_MAX;
    int maxDegree = INT_MIN;
    
    int minVertex = -1;
    int maxVertex = -1;

    for (int i = 0; i < vertices; i++) {
        int degree = 0;

        for (int j = 0; j < vertices; j++) {
            if (i != j && graph[i][j] != 0 && graph[i][j] != INF) {
                degree++;
            }
        }

        if (degree < minDegree) {
            minDegree = degree;
            minVertex = i;
        }

        if (degree > maxDegree) {
            maxDegree = degree;
            maxVertex = i;
        }
    }

    printf("--- Vertex Degree Analysis ---\n");
    printf("Vertex with the Lowest Edges:  Vertex %d (Degree: %d)\n", minVertex, minDegree);
    printf("Vertex with the Highest Edges: Vertex %d (Degree: %d)\n", maxVertex, maxDegree);
}

int main() {
    int vertices = 4;
    
    int graph[MAX][MAX] = {
        {0,   12,  5,   0},
        {12,  0,   9,   20},
        {5,   9,   0,   2},
        {0,   20,  2,   0}
    };
    findMinMaxDegree(graph, vertices);

    return 0;
}