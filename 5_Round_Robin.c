#include <stdio.h>

int main()
{
    int n, tq, i, time = 0;
    int at[10], bt[10], rt[10];
    int ct[10], tat[10], wt[10];
    float avgtat = 0, avgwt = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++)
    {
        printf("Enter AT and BT: ");
        scanf("%d%d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    int completed = 0; // This counts how many processes have finished.

    while (completed < n) // "Repeat the scheduling process until all processes are completed."
    {
        int done = 1;

        for (i = 0; i < n; i++)
        {
            if (rt[i] > 0 && at[i] <= time)
            {
                done = 0;
                printf("| t=%d P%d ", time, i + 1);

                if (rt[i] > tq)
                {
                    time = time + tq;
                    rt[i] = rt[i] - tq;
                }
                else
                {
                    time += rt[i];
                    rt[i] = 0;
                    ct[i] = time;
                    completed++;
                }
            }
        }

        if (done == 1) // This executes when no process is ready at the current time.
        {
            printf("| t=%d Idle ", time);
            time++;
        }
    }

    printf("| t=%d\n", time);

    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");

    for (i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];

        avgtat = avgtat + tat[i];
        avgwt = avgwt + wt[i];

        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
    }

    printf("\nAverage TAT = %.2f", avgtat / n);
    printf("\nAverage WT = %.2f\n", avgwt / n);

    getch();
}
