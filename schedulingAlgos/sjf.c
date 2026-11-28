/*SJF Algo:
At every scheduling decision, check which processes have arrived and are unfinished. 
Select the one with the smallest burst time. Repeat until all processes finish.
- done[] keeps track of processes that have already completed.
- We search for the shortest burst time among processes whose arrival time is less than or equal to the current time.
- min stores the index of the selected process.
- If no process has arrived, the CPU remains idle and time advances.
- The selected process executes completely because this is non-preemptive SJF.
*/

#include<stdio.h>


int main(){
    int n, completed=0;
    int p[10], at[10], bt[10], ct[10], tat[10], wt[10];
    float atat = 0, awt = 0;
    
    printf("Enter Number of Processes: ");
    scanf("%d", &n);

    int i;
    printf("Enter the AT and BT for: \n");
    for(int i=0; i<n; i++){
        p[i] = i;
        printf("P%d: ", i);
        scanf("%d%d", &at[i], &bt[i]);
    }

    int done[10] = {0};
    int time = 0;

    while(completed<n){
        int min = -1;
        
        //Choosing the process to serve CPU:
        int i;
        for(i=0; i<n; i++){
            if(!done[i] && at[i]<=time){
                if(min == -1 || bt[i] < bt[min])
                    min = i;
            }
        }

        //if No process found:
        if(min == -1){
            time ++;
            continue;
        }

        time += bt[min];
        ct[min] = time;
        tat[min] = ct[min]-at[min];
        wt[min] = tat[min] - bt[min];
        awt += wt[min];
        atat += tat[min];
        completed++;
        done[min] = 1;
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