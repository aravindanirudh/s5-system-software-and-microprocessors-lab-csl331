#include <stdio.h>
#include <stdlib.h>
void main() {
    int f[50], index[50], i, n, st, len, j, c, k, ind, count = 0;

    // Initialization of all blocks to 0
    for (i = 0; i < 50; i++)
        f[i] = 0;

x: // Label to enter more files
    // Input index block
    printf("Enter the index block: ");
    scanf("%d", &ind);

    // Check if index block is free
    if (f[ind] != 1) {
        printf("Enter no of blocks needed and no of files for the index %d on the disk: ", ind);
        scanf("%d", &n);

        count = 0; // Reset count for each new file entry

         // Input file indexes
        for (i = 0; i < n; i++) {
            scanf("%d", &index[i]);
            if (f[index[i]] == 0)
                count++;
        }

        // If all blocks are free, allocate them
        if (count == n) {
            for (j = 0; j < n; j++) {
                f[index[j]] = 1;
            }

            printf("Allocated\n");
            printf("File Indexed\n");

            for (k = 0; k < n; k++)
                printf("%d------->%d : %d\n", ind, index[k], f[index[k]]);
        }
        else {
            printf("File in the index is already allocated \n");
            printf("Enter another file index\n");
            goto x;
        }
    }
    // If index block is already allocated
    else {
        printf("Index is already allocated \n");
        goto x;
    }

    // Ask user if they want to enter more files
    printf("Do you want to enter more file(Yes - 1/No - 0)? ");
    scanf("%d", &c);
    if (c == 1)
        goto x;
}