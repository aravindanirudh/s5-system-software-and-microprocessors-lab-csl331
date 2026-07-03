#include<stdio.h>
void main() {
    int n,i,min,pid[20],ct[20],bt[20],at[20],tat[20],wt[20], p[20];
    int timee=0,completed=0,done[20]={0};
    float totaltat=0,totalwt=0;
    printf("Enter no.of process: \n");
    scanf("%d",&n);
    for(i=0;i<n;i++) {
        printf("Enter arrival time,burst time and priority of P%d: ",i+1);
        scanf("%d%d%d",&at[i],&bt[i],&p[i]);
        pid[i]=i+1;
    }

    // Main logic for Priority CPU Scheduling
    while(completed<n) { // till all processes are completed
        int highe = 9999; // very high value for comparison of priority (assuming lower number means higher priority)
        min=-1; // to store index of process with highest priority
        for(i=0;i<n;i++) {
            if(!done[i] && at[i]<=timee && p[i]<highe) { // process is not done, has arrived and has higher priority
                min=i;
                highe=p[i];
            }
        }
        if(min!=-1) {
            ct[min]=timee+bt[min];
            timee=ct[min];
            completed++;
            done[min]=1;
        }
        else
            timee++;
    }

    printf("process\tarrivaltime\tbursttime\tpriority\tcompletiontime\tturnaroundtime\twaitingtime\n");
    for(i=0;i<n;i++) {
        tat[i]=ct[i]-at[i];
        wt[i]=tat[i]-bt[i];
        printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n",pid[i],at[i],bt[i],p[i],ct[i],tat[i],wt[i]);
        totaltat+=tat[i];
        totalwt+=wt[i];
    }
    printf("Average turnaround time = %.2f\n",totaltat/n);
    printf("Average waiting time = %.2f\n",totalwt/n);
}