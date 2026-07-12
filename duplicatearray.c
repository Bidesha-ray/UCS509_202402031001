//count and display(count,index) of duplicates in a 1d array
#include <stdio.h>

int main()
{
    int a[100], n;
    int i, j, count;

    printf("Enter size of array: ");
    scanf("%d", &n);

    printf("Enter array elements:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
    }

    printf("\nDuplicate Elements:\n");

    for(i = 0; i < n; i++)
    {
        count = 1;

        for(j = 0; j < i; j++)
        {
            if(a[i] == a[j])
                break;
        }

        if(j == i)
        {
            for(j = i + 1; j < n; j++)
            {
                if(a[i] == a[j])
                    count++;
            }

            if(count > 1)
            {
                printf("Element = %d, Count = %d, Index = %d\n",
                       a[i], count, i);
            }
        }
    }

    return 0;
}
