#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int n, i, currentTime = 0, completed = 0;
    int at[10], bt1[10], bt2[10], ready[10];
    int stage[10] = {0}, done[10] = {0};
    int ct[10], wt[10], tat[10];
    int pos, burst, totalWT = 0, totalTAT = 0;

    srand(time(NULL));

    printf("Enter number of processes (max 10): ");
    scanf("%d", &n);

    if (n < 1 || n > 10)
        return 1;

   for (i = 0; i < n; i++)
   {
       printf("Enter arrival time and first burst for P%d: ", i + 1);
       scanf("%d%d", &at[i], &bt1[i]);

        if (at[i] < 0 || bt1[i] <= 0)
            return 1;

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
            if (!done[i] && ready[i] <= currentTime)
            {
                burst = (stage[i] == 0) ? bt1[i] : bt2[i];

                 if (pos == -1 ||
                     burst < ((stage[pos] == 0) ? bt1[pos] : bt2[pos]))
                     pos = i;
            }
        }

        if (pos == -1)
        {
            int next = -1;

            for (i = 0; i < n; i++)
                if (!done[i] &&
                    (next == -1 || ready[i] < ready[next]))
                    next = i;

            printf("| IDLE %d-%d ", currentTime, ready[next]);
            currentTime = ready[next];
            continue;
        }

        burst = (stage[pos] == 0) ? bt1[pos] : bt2[pos];

        printf("| P%d %d-%d ", pos + 1, currentTime,
               currentTime + burst);

        currentTime += burst;

        if (stage[pos] == 0)
        {
             stage[pos] = 1;
             ready[pos] = currentTime + 2;
        }
        else
        {
             done[pos] = 1;
             ct[pos] = currentTime;
             completed++;
        }
   }

   printf("|\n\nProcess\tWT\tTAT\n");

   for (i = 0; i < n; i++)
   {
       tat[i] = ct[i] - at[i];
       wt[i] = tat[i] - bt1[i] - bt2[i] - 2;

        totalWT += wt[i];
        totalTAT += tat[i];

        printf("P%d\t%d\t%d\n", i + 1, wt[i], tat[i]);
    }

    printf("Average WT = %.2f\n", (float)totalWT / n);
    printf("Average TAT = %.2f\n", (float)totalTAT / n);

    return 0;
}
