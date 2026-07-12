//find the smallest number c.
#include <stdio.h>

int main() {
    int n, i;

    printf("Enter the number of elements: ");
    scanf("%d", &n);

    int a[n];

    printf("Enter the elements:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    int smallest = a[0];

    for(i = 1; i < n; i++) {
        if(a[i] < smallest) {
            smallest = a[i];
        }
    }

    printf("Smallest number = %d", smallest);

    return 0;
}