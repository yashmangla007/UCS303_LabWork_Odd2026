#include <stdio.h>

#define MAX 20
#define SIZE 10000

struct Process
{
    int id, at, bt, pr;
    int ct, tat, wt, rem;
};

struct Gantt
{
    int pid;
    int start, end;
};

struct Process p[MAX];
struct Gantt g[SIZE];

int n, gc = 0;

// Add an execution segment to Gantt chart
void addGantt(int pid, int start, int end)
{
    if(start == end)
        return;

    if(gc > 0 && g[gc-1].pid == pid && g[gc-1].end == start)
    {
        g[gc-1].end = end;
        return;
    }

    g[gc].pid = pid;
    g[gc].start = start;
    g[gc].end = end;
    gc++;
}

// Calculate TAT and WT
void calculateMetrics()
{
    float awt = 0, atat = 0;

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");

    for(int i = 0; i < n; i++)
    {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        awt += p[i].wt;
        atat += p[i].tat;

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
        p[i].id, p[i].at, p[i].bt,
        p[i].ct, p[i].tat, p[i].wt);
    }

    printf("\nAverage Waiting Time: %.3f", awt/n);
    printf("\nAverage Turnaround Time: %.3f\n", atat/n);
}

// Display Gantt Chart
void displayGantt()
{
    printf("\nGantt Chart:\n");

    for(int i = 0; i < gc; i++)
    {
        printf("|  P%d  ", g[i].pid);
    }

    printf("|\n");

    for(int i = 0; i < gc; i++)
    {
        printf("%-7d", g[i].start);
    }

    printf("%d\n", g[gc-1].end);
}

// FCFS Scheduling
void FCFS()
{
    int done[MAX] = {0};
    int time = 0, completed = 0;

    while(completed < n)
    {
        int min = -1;

        for(int i = 0; i < n; i++)
        {
            if(!done[i] && p[i].at <= time)
            {
                if(min == -1 || p[i].at < p[min].at)
                    min = i;
            }
        }

        if(min == -1)
        {
            time++;
            continue;
        }

        int start = time;
        time += p[min].bt;

        p[min].ct = time;
        done[min] = 1;
        completed++;

        addGantt(p[min].id, start, time);
    }
}

// SJF Non-Preemptive
void SJF()
{
    int done[MAX] = {0};
    int time = 0, completed = 0;

    while(completed < n)
    {
        int min = -1;

        for(int i = 0; i < n; i++)
        {
            if(!done[i] && p[i].at <= time)
            {
                if(min == -1 || p[i].bt < p[min].bt)
                    min = i;
            }
        }

        if(min == -1)
        {
            time++;
            continue;
        }

        int start = time;
        time += p[min].bt;

        p[min].ct = time;
        done[min] = 1;
        completed++;

        addGantt(p[min].id, start, time);
    }
}

// Priority Non-Preemptive
void Priority()
{
    int done[MAX] = {0};
    int time = 0, completed = 0;

    while(completed < n)
    {
        int high = -1;

        for(int i = 0; i < n; i++)
        {
            if(!done[i] && p[i].at <= time)
            {
                if(high == -1 || p[i].pr < p[high].pr)
                    high = i;
            }
        }

        if(high == -1)
        {
            time++;
            continue;
        }

        int start = time;
        time += p[high].bt;

        p[high].ct = time;
        done[high] = 1;
        completed++;

        addGantt(p[high].id, start, time);
    }
}

// Round Robin Scheduling
void RoundRobin(int quantum)
{
    int q[SIZE];
    int front = 0, rear = 0, count = 0;
    int next = 0, completed = 0;
    int time = 0;

    // Sort indices by arrival time, without changing process data
    int order[MAX];

    for(int i = 0; i < n; i++)
        order[i] = i;

    for(int i = 0; i < n-1; i++)
    {
        for(int j = i+1; j < n; j++)
        {
            if(p[order[i]].at > p[order[j]].at)
            {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    for(int i = 0; i < n; i++)
        p[i].rem = p[i].bt;

    time = p[order[0]].at;

    while(next < n && p[order[next]].at <= time)
    {
        q[rear] = order[next];
        rear = (rear + 1) % SIZE;
        count++;
        next++;
    }

    while(completed < n)
    {
        if(count == 0)
        {
            time = p[order[next]].at;

            while(next < n && p[order[next]].at <= time)
            {
                q[rear] = order[next];
                rear = (rear + 1) % SIZE;
                count++;
                next++;
            }
        }

        int current = q[front];
        front = (front + 1) % SIZE;
        count--;

        int run;

        if(p[current].rem > quantum)
            run = quantum;
        else
            run = p[current].rem;

        int start = time;
        time += run;
        p[current].rem -= run;

        addGantt(p[current].id, start, time);

        // Add newly arrived processes
        while(next < n && p[order[next]].at <= time)
        {
            q[rear] = order[next];
            rear = (rear + 1) % SIZE;
            count++;
            next++;
        }

        if(p[current].rem > 0)
        {
            q[rear] = current;
            rear = (rear + 1) % SIZE;
            count++;
        }
        else
        {
            p[current].ct = time;
            completed++;
        }
    }
}

int main()
{
    int choice, quantum;

    printf("Enter number of processes (1-%d): ", MAX);
    scanf("%d", &n);

    if(n < 1 || n > MAX)
    {
        printf("Invalid number of processes.\n");
        return 1;
    }

    printf("\nEnter AT and BT for each process:\n");

    for(int i = 0; i < n; i++)
    {
        p[i].id = i;
        printf("P%d: ", i);
        scanf("%d%d", &p[i].at, &p[i].bt);

        if(p[i].at < 0 || p[i].bt <= 0)
        {
            printf("Invalid arrival or burst time.\n");
            return 1;
        }
    }

    printf("\n1. FCFS");
    printf("\n2. SJF (Non-Preemptive)");
    printf("\n3. Priority Scheduling (Non-Preemptive)");
    printf("\n4. Round Robin");

    printf("\n\nEnter your choice: ");
    scanf("%d", &choice);

    if(choice == 3)
    {
        printf("\nEnter priority for each process (smaller number = higher priority):\n");

        for(int i = 0; i < n; i++)
        {
            printf("P%d: ", p[i].id);
            scanf("%d", &p[i].pr);
        }
    }

    switch(choice)
    {
        case 1:
            printf("\nFCFS Scheduling\n");
            FCFS();
            break;

        case 2:
            printf("\nSJF Scheduling\n");
            SJF();
            break;

        case 3:
            printf("\nPriority Scheduling\n");
            Priority();
            break;

        case 4:
            printf("\nEnter Time Quantum: ");
            scanf("%d", &quantum);

            if(quantum <= 0)
            {
                printf("Invalid time quantum.\n");
                return 1;
            }

            printf("\nRound Robin Scheduling\n");
            RoundRobin(quantum);
            break;

        default:
            printf("Invalid choice.\n");
            return 1;
    }

    displayGantt();
    calculateMetrics();

    return 0;
}