#include <stdio.h>
void main() {
    int f[50], i, st, len, j, c, k, count = 0;
    
    // Initialise all blocks as free
    for (i = 0; i < 50; i++)
        f[i] = 0;

    printf("Files allocated are:\n");

r: // Label for allocating more files
    count = 0;

    printf("Enter starting block and length of file: ");
    scanf("%d%d", &st, &len);

    // Check if the blocks from st to (st+len-1) are free
    for (k = st; k < (st + len); k++) {
        if (f[k] == 0)
            count++;
    }

    // If enough free blocks are found, allocate them
    if (count == len) {
        for (j = st; j < (st + len); j++) {
            f[j] = 1;
            printf("%d\t%d\n", j, f[j]);
        }
        if (j == (st + len))
            printf("The file is allocated to disk\n");
    }
    // If not enough free blocks, do not allocate
    else {
        printf("The file is not allocated\n");
    }

    printf("Do you want to enter more file(Yes - 1/No - 0)? ");
    scanf("%d", &c);
    if (c == 1)
        goto r;
}
