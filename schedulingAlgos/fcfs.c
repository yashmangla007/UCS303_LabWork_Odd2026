/*FCFS Algo:
- We sort processes by arrival time.
- Time tracks the current CPU time.
- If the CPU is idle because the next process hasn't arrived, we move time forward to its arrival.
- Once a process finishes, we calculate its CT, TAT and WT.
*/

#include<stdio.h>

int main(){
    
    int n;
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

    //Sorting as per AT:
    for(i=0; i<n; i++){
        int j;
        for(j=i+1; j<n; j++){
            if(at[i]>at[j]){
                int temp = p[j];
                p[j] = p[i];
                p[i] = temp;

                temp = bt[j];
                bt[j] = bt[i];
                bt[i] = temp;

                temp = at[j];
                at[j] = at[i];
                at[i] = temp;
            }
        }
    }

    int time= 0;
    for(int i=0; i<n; i++){

        //if CPU is idle:
        if(time<at[i]){
            time = at[i];
        }

        time += bt[i];
        ct[i]= time;
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        awt += wt[i];
        atat += tat[i];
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