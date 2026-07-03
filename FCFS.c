#include <stdio.h>
void main() {
    int n, i, time = 0; // 'time' keeps track of current time
    int bt[20], at[20], ct[20], tat[20], wt[20], pid[20];
    float total_tat = 0, total_wt = 0;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter Arrival Time and Burst Time for each process: \n");
    for (i = 0; i < n; i++) {
        printf("P%d: ", i + 1); // Process ID starts from 1
        scanf("%d %d", &at[i], &bt[i]);
        pid[i] = i + 1; // Store process ID
    }

    // Sort processes by Arrival Time (simple bubble sort)
    for (i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (at[j] > at[j + 1]) {
                // Swap arrival times
                int temp = at[j];
                at[j] = at[j + 1];
                at[j + 1] = temp;

                // Swap burst times
                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                // Swap process IDs
                temp = pid[j];
                pid[j] = pid[j + 1];
                pid[j + 1] = temp;
            }
        }
    }

    // Calculate CT, TAT, WT
    for (i = 0; i < n; i++) {
        if (time < at[i])
            time = at[i]; // CPU idle till process arrives

        ct[i] = time + bt[i]; // completion time = current time + burst time
        time = ct[i]; // update current time to completion time

        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        total_tat += tat[i];
        total_wt += wt[i];
    }

    // Print results
    printf("\nTable\n%-10s%-10s%-10s%-10s%-10s%-10s\n", "Process", "AT", "BT", "CT", "TAT", "WT");
    for (i = 0; i < n; i++) {
        printf("P%-9d%-10d%-10d%-10d%-10d%-10d\n", pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }
    printf("\nAverage Turnaround Time: %.2f\n", total_tat/n);
    printf("Average Waiting Time: %.2f\n", total_wt/n);
}