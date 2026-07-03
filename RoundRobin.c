#include <stdio.h>
void main() {
    int n, i, tq;
    int at[100], bt[100], ct[100], tat[100], wt[100], rt[100];
    int readyq[100], front = 0, rear = 0, visited[100] = {0};
    
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    // No need to use PID array
    for (i = 0; i < n; i++) {
        printf("Enter arrival and burst time of P%d: ", i + 1);
        scanf("%d%d", &at[i], &bt[i]);
        rt[i] = bt[i]; // Remaining time = burst time
    }
    
    printf("Enter the time quantum: ");
    scanf("%d", &tq);
    
    // Add all processes that arrive at time 0 into the ready queue and mark as visited (entered queue once)
    for (i = 0; i < n; i++) {
        if (at[i] == 0 && !visited[i]) {
            readyq[rear++] = i;
            visited[i] = 1;
        }
    }

    // Initialize current time (timee) and completed process count
    int timee = 0, completed = 0;
    
    while (completed < n) {
        // If ready queue is empty, find the next arriving process  
        if (front == rear) {
            int minat = 100000, idx = -1;
            for (i = 0; i < n; i++) {
                if (!visited[i] && at[i] < minat) {
                    minat = at[i];
                    idx = i;
                }
            }
            timee = minat;
            readyq[rear++] = idx;
            visited[idx] = 1;
            continue;
        }
        
        // Dequeue the next process
        int idx = readyq[front++];
        
        // Process finishes in this time slice
        if (rt[idx] <= tq) {
            timee += rt[idx];
            rt[idx] = 0;
            ct[idx] = timee;
            tat[idx] = ct[idx] - at[idx];
            wt[idx] = tat[idx] - bt[idx];
            completed++;
        } 
        // Process does not finish in this time slice
        else {
            timee += tq;
            rt[idx] -= tq;
        }

        // After CPU time advances, new processes might have arrived and need to be added to the ready queue
        for (i = 0; i < n; i++) {
            if (!visited[i] && at[i] <= timee) {
                readyq[rear++] = i;
                visited[i] = 1;
            }
        }

        // If the current process is not finished, reinsert it at the end of the queue
        if (rt[idx] > 0) {
            readyq[rear++] = idx;
        }
    }

    float totaltat = 0, totalwt = 0;

    printf("\nProcess\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t\t%d\t\t%d\n", i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
        totaltat += tat[i];
        totalwt += wt[i];
    }

    printf("Average Turnaround Time = %.2f\n", totaltat / n);
    printf("Average Waiting Time = %.2f\n", totalwt / n);
}