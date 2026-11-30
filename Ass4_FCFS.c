#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main()
{
    int n, i, t = 0, completed = 0;
    int at[10], bt1[10], bt2[10];
    int ready[10], stage[10] = {0};
    int done[10] = {0}, ct[10], wt[10], tat[10];
    int totalwt = 0, totaltat = 0;
    int pos, start, burst;

    srand(time(NULL));

    printf("Enter number of processes (1 to 10): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 10)           /* ADDED: check n */
    {
        printf("Invalid number of processes.\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter arrival and first burst for P%d: ", i + 1);
        if (scanf("%d%d", &at[i], &bt1[i]) != 2 || at[i] < 0 || bt1[i] < 1)       /* ADDED: check input
        {
            printf("Invalid input.\n");
            return 1;
        }

        bt2[i] = rand() % 10 + 1;
        ready[i] = at[i];

        printf("Second burst of P%d = %d\n", i + 1, bt2[i]);
    }

    printf("\nGantt Chart:\n");

    while (completed < n)
    {
        pos = -1;

        for (i = 0; i < n; i++)
        {
            if (!done[i] && ready[i] <= t)
            {
                if (pos == -1 || ready[i] < ready[pos])
                    pos = i;
            }
        }

        if (pos == -1)
        {
            t++;
            continue;
        }

        burst = (stage[pos] == 0) ? bt1[pos] : bt2[pos];

        start = t;
        t = t + burst;

        printf("| P%d (%d-%d) ", pos + 1, start, t);

        if (stage[pos] == 0)
        {
             stage[pos] = 1;
             ready[pos] = t + 2;
        }
        else
        {
             done[pos] = 1;
             ct[pos] = t;
             completed++;
        }
    }

    printf("|\n\nProcess\tWT\tTAT\n");

    for (i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt1[i] - bt2[i] - 2;

        totalwt += wt[i];
        totaltat += tat[i];

        printf("P%d\t%d\t%d\n", i + 1, wt[i], tat[i]);
    }

    printf("\nAverage WT = %.2f", (float)totalwt / n);
    printf("\nAverage TAT = %.2f\n", (float)totaltat / n);

    return 0;
}
