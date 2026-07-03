#include <stdio.h>
#include <stdlib.h>
void main() {
    int f[50], p, i, st, len, j, c, k, a;

    for (i = 0; i < 50; i++)
        f[i] = 0;

    // Input number of already allocated blocks
    printf("Enter how many blocks already allocated: ");
    scanf("%d", &p);

    // Mark already allocated blocks with '1'
    printf("Enter blocks already allocated: ");
    for (i = 0; i < p; i++) {
        scanf("%d", &a);
        f[a] = 1;
    }

x: // Label for goto statement
    printf("Enter index starting block and length: ");
    scanf("%d%d", &st, &len);

    // Set k to length of blocks needed, because we may need to allocate more blocks if some are already allocated.
    k = len;

    // Check if starting block is free and allocate blocks
    if (f[st] == 0) {
        for (j = st; j < (st + k); j++) {
            // If block is free, allocate it
            if (f[j] == 0) {
                f[j] = 1;
                printf("%d -------> %d\n", j, f[j]);
            }
            // If block is already allocated, increment k to allocate an additional block
            else{
                printf("%d Block is already allocated\n", j);
                k++;
            }
        }
    }
    // If starting block is already allocated
    else {
        printf("%d starting block is already allocated\n", st);
        printf("Do you want to enter more file(Yes - 1 / No - 0)? ");
        scanf("%d", &c);
        if (c == 1)
            goto x;
        else
            exit(0);
    }
}
