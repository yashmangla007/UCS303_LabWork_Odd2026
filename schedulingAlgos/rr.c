
#include <stdio.h>

#define SIZE 10000

int main()
{
    int n, i, j, time = 0, quantum;
    int at[20], bt[20], rem[20], ct[20];
    int tat[20], wt[20], p[20];
    int q[SIZE], front = 0, rear = 0, count = 0;
    int next = 0, temp, current, run;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        p[i] = i;
        printf("Enter Arrival Time and Burst Time for P%d: ", i);
        scanf("%d%d", &at[i], &bt[i]);
        rem[i] = bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    // Sort processes according to arrival time
    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(at[i] > at[j])
            {
                temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                temp = rem[i];
                rem[i] = rem[j];
                rem[j] = temp;

                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    time = at[0];

    // Add processes that have arrived
    while(next < n && at[next] <= time)
    {
        q[rear] = next;
        rear = (rear + 1) % SIZE;
        count++;
        next++;
    }

    while(count > 0)
    {
        current = q[front];
        front = (front + 1) % SIZE;
        count--;

        if(rem[current] > quantum)
            run = quantum;
        else
            run = rem[current];

        time += run;
        rem[current] -= run;

        // Add newly arrived processes
        while(next < n && at[next] <= time)
        {
            q[rear] = next;
            rear = (rear + 1) % SIZE;
            count++;
            next++;
        }

        if(rem[current] > 0)
        {
            q[rear] = current;
            rear = (rear + 1) % SIZE;
            count++;
        }
        else
        {
            ct[current] = time;
        }

        // If queue is empty, jump to next arrival
        if(count == 0 && next < n)
        {
            time = at[next];

            while(next < n && at[next] <= time)
            {
                q[rear] = next;
                rear = (rear + 1) % SIZE;
                count++;
                next++;
            }
        }
    }

    // Calculate TAT and WT
    for(i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        p[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    return 0;
}
