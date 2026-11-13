#include <stdio.h>

void towerOfHanoi(int n, const char* source, const char* auxiliary, const char* destination) {
    if (n == 1) {
        printf("Move ring 1 from %s to %s\n", source, destination);
        return;
    }

    towerOfHanoi(n - 1, source, destination, auxiliary);

    printf("Move ring %d from %s to %s\n", n, source, destination);

    towerOfHanoi(n - 1, auxiliary, source, destination);
}

int main() {
    int numRings = 5;

    printf("--- Tower of Hanoi Solution for %d Rings ---\n", numRings);
    towerOfHanoi(numRings, "Source", "Auxiliary", "Destination");

    return 0;
}