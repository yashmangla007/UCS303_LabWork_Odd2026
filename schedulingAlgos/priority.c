/*Priority Scheduling Algo:
At every scheduling decision, find the arrived and unfinished process with the smallest priority number. 
Execute it completely, then repeat.
- pr[] stores the priority of each process.
- high stores the index of the process with the highest priority (smallest priority number).
- Only processes that have already arrived are considered.
- Once selected, a process runs until completion.
- If two processes have the same priority, the one encountered first in the input gets selected.
*/

#include<stdio.h>


int main(){
    int n, completed=0;
    int p[10], at[10], bt[10], pr[10], ct[10], tat[10], wt[10];
    float atat = 0, awt = 0;
    
    printf("Enter Number of Processes: ");
    scanf("%d", &n);

    int i;
    printf("Enter the AT, BT and Priority for: \n");
    for(int i=0; i<n; i++){
        p[i] = i;
        printf("P%d: ", i);
        scanf("%d%d%d", &at[i], &bt[i], &pr[i]);
    }

    int done[10] = {0};
    int time = 0;

    while(completed<n){
        int high = -1;
        
        //Choosing the process to serve CPU:
        int i;
        for(i=0; i<n; i++){
            if(!done[i] && at[i]<=time){
                if(high == -1 || pr[i] < pr[high])
                    high = i;
            }
        }

        //if No process found:
        if(high == -1){
            time ++;
            continue;
        }

        time += bt[high];
        ct[high] = time;
        tat[high] = ct[high]-at[high];
        wt[high] = tat[high] - bt[high];
        awt += wt[high];
        atat += tat[high];
        completed++;
        done[high] = 1;
    }
    
    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++){
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        p[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage WT: %.2f", awt/n);
    printf("\nAverage TAT: %.2f", atat/n);

    return 0;
}