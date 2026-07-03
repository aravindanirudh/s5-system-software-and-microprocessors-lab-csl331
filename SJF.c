#include<stdio.h>
void main() {
    int n,i,min,pid[20],ct[20],bt[20],at[20],tat[20],wt[20];
    int timee=0,completed=0,done[20]={0};
    float totaltat=0,totalwt=0;
    printf("Enter no.of process: ");
    scanf("%d",&n);
    for(i=0;i<n;i++) {
        printf("Enter arrival time and burst time of P%d: ",i+1);
        scanf("%d %d",&at[i],&bt[i]);
        pid[i]=i+1;
    }

    // Main part
    while(completed<n) {
        int shorte = 9999; // Holds the smallest burst time found so far (initialized to a big number)
        min=-1; // Holds the index of the process with the smallest burst time

        // Find the process with the smallest burst time among the processes that have arrived and are not yet done
        for(i=0;i<n;i++) {
            if(!done[i] && at[i]<=timee && bt[i]<shorte) { // Check if process is not done, has arrived, and has a smaller burst time than the current smallest
                min=i; // Store the index of the process with the smallest burst time
                shorte=bt[i]; // Update the smallest burst time found so far
            }
        }
        if(min!=-1) { // If a process is found, update its completion time and mark it as done
            ct[min]=timee+bt[min];
            timee=ct[min];
            completed++;
            done[min]=1;
        }
        else
            timee++; // If no process is found, increment the current time
    }

    // Printing the results
    printf("process\tarrivaltime\tbursttime\tcompletiontime\tturnaroundtime\twaitingtime\n");
    for(i=0;i<n;i++) {
        tat[i]=ct[i]-at[i];
        wt[i]=tat[i]-bt[i];
        printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n",pid[i],at[i],bt[i],ct[i],tat[i],wt[i]);
        totaltat+=tat[i];
        totalwt+=wt[i];
    }
    printf("Average turnaround time = %.2f\n",totaltat/n);
    printf("Average waiting time = %.2f\n",totalwt/n);
}