#include <stdio.h>
int main() {
    int m, n, i, j, count = 0;
    printf("Enter the no. of processes and resources: ");
    scanf("%d %d", &m, &n);

    int allocation[m][n], max[m][n], available[n];
    int need[m][n], finish[m], work[n], safeSequence[m];

    printf("Enter the allocation matrix: ");
    for(i = 0; i < m; i++) {
        for(j = 0; j < n; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    printf("Enter the max matrix: ");
    for(i = 0; i < m; i++) {
        for(j = 0; j < n; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter the available matrix: ");
    for(i = 0; i < n; i++) {
        scanf("%d", &available[i]);
        work[i] = available[i];
    }

    for(i = 0; i < m; i++) {
        finish[i] = 0;
        for(j = 0; j < n; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    while (count < m) {
        int found = 0;
        for(i = 0; i < m; i++) {
            if (!finish[i]) {
                for(j = 0; j < n; j++) {
                    if (need[i][j] > work[j])
                        break;
                }
                if (j == n) {
                    for(int k = 0; k < n; k++) {
                        work[k] += allocation[i][k];
                    }
                    safeSequence[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) {
            printf("System is in UNSAFE state. No safe sequence!\n");
            return 0;
        }
    }

    printf("System is in SAFE state!\n");
    printf("Safe sequence: ");
    for(i = 0; i < m; i++) {
        printf("P%d ", safeSequence[i]);
    }
    printf("\n");

    return 0;
}