#include <stdio.h>
#include <limits.h>

#define MAX 100
#define INF 9999

void findMinMaxWeights(int graph[MAX][MAX], int vertices) {
    int minWeight = INT_MAX;
    int maxWeight = INT_MIN;
    
    int minU = -1, minV = -1;
    int maxU = -1, maxV = -1;
    int edgeCount = 0;

    for (int i = 0; i < vertices; i++) {
        for (int j = 0; j < vertices; j++) {
            
            if (i == j || graph[i][j] == 0 || graph[i][j] == INF) {
                continue;
            }

            edgeCount++;
            int weight = graph[i][j];

            if (weight < minWeight) {
                minWeight = weight;
                minU = i;
                minV = j;
            }

            if (weight > maxWeight) {
                maxWeight = weight;
                maxU = i;
                maxV = j;
            }
        }
    }

    if (edgeCount == 0) {
        printf("The graph has no edges.\n");
        return;
    }

    printf("--- Graph Edge Weight Analysis ---\n");
    printf("Lowest Weight Edge:   %d -> %d with weight %d\n", minU, minV, minWeight);
    printf("Highest Weight Edge:  %d -> %d with weight %d\n", maxU, maxV, maxWeight);
}

int main() {
    int vertices = 4;
    
    int graph[MAX][MAX] = {
        {0,   12,  5,   0},
        {12,  0,   9,   20},
        {5,   9,   0,   2},
        {0,   20,  2,   0}
    };

    findMinMaxWeights(graph, vertices);

    return 0;
}