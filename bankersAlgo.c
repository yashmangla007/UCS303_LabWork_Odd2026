#include <stdio.h>

int main()
{
    int n, m, i, j, k;
    int allocation[10][10], max[10][10];
    int need[10][10], available[10];
    int finish[10] = {0}, safe[10];
    int count = 0, found;

    printf("Enter No. of Processes: ");
    scanf("%d", &n);

    printf("Enter No. of Resources: ");
    scanf("%d", &m);

    printf("Enter Allocation:\n");
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
            scanf("%d", &allocation[i][j]);
    }

    printf("Enter Maximum:\n");
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
            scanf("%d", &max[i][j]);
    }

    printf("Enter Available Resources:\n");
    for(j = 0; j < m; j++)
        scanf("%d", &available[j]);

    // Calculate Need matrix
    for(i = 0; i < n; i++)
    {
        for(j = 0; j < m; j++)
            need[i][j] = max[i][j] - allocation[i][j];
    }

    // Safety Algorithm
    while(count < n)
    {
        found = 0;

        for(i = 0; i < n; i++)
        {
            if(finish[i] == 0)
            {
                for(j = 0; j < m; j++)
                {
                    if(need[i][j] > available[j])
                        break;
                }

                if(j == m)
                {
                    for(k = 0; k < m; k++)
                        available[k] += allocation[i][k];

                    safe[count++] = i;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if(found == 0)
            break;
    }

    // Display result
    if(count == n)
    {
        printf("\nSystem is in safe state.\n");
        printf("Safe sequence is: ");

        for(i = 0; i < n; i++)
            printf("P%d ", safe[i]);

        printf("\n");
    }
    else
    {
        printf("\nNot a safe state.\n");
        printf("No safe sequence exists.\n");
    }

    return 0;
}