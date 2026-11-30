#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define IO 2                             /* fixed IO wait */

int main() {
    int cnt, j, n, t = 0, remain, tq, ran = 0, g = 0;
    int at[10], bt[10], bt2[10], rt[10], ready[10];
    int step[10] = {0}, ct[10];    /* step: 0 = 1st burst, 1 = 2nd burst, 2 = finished */
    int gp[500], gs[500], ge[500]; /* Gantt chart (process 0 = idle) */
    float wt = 0, tat = 0;

    srand(time(0));
    printf("Enter Total Process: ");
    scanf("%d", &n);
    remain = n;
    for (cnt = 0; cnt < n; cnt++) {
        printf("Enter Arrival Time and Burst Time for Process %d: ", cnt + 1);
        scanf("%d %d", &at[cnt], &bt[cnt]);
        bt2[cnt] = rand() % 5 + 1;     /* random next burst (1 to 5) */
        rt[cnt] = bt[cnt];             /* remaining time of current burst */
        ready[cnt] = at[cnt];          /* time the process becomes ready */
    }
    printf("Enter Time Quantum: ");
    scanf("%d", &tq);

    cnt = 0;
    while (remain != 0) {
        /* give one turn to process cnt, if it is ready */
        if (step[cnt] < 2 && ready[cnt] <= t) {
             int run = (rt[cnt] < tq) ? rt[cnt] : tq;
             gp[g] = cnt + 1; gs[g] = t; t += run; ge[g] = t; g++;
             rt[cnt] -= run;
             ran = 1;

            if (rt[cnt] == 0) {                             /* current burst over */
                if (step[cnt] == 0) {                       /* go for IO, then 2nd burst */
                    step[cnt] = 1;
                    ready[cnt] = t + IO;
                    rt[cnt] = bt2[cnt];
                } else {                                    /* process finished */
                    step[cnt] = 2;
                    ct[cnt] = t;
                    remain--;
                }
            }
        }

        cnt++;
        if (cnt == n) {                                     /* one full round over */
            cnt = 0;
            if (ran == 0 && remain > 0) {              /* nobody ran -> CPU idle */
                int next = 9999;
                for (j = 0; j < n; j++)
                     if (step[j] < 2 && ready[j] < next) next = ready[j];
                gp[g] = 0; gs[g] = t; ge[g] = next; g++;
                t = next;
            }
            ran = 0;
        }
   }

   printf("\nGantt Chart:\n");
   for (j = 0; j < g; j++) {
       if (gp[j] == 0) printf("| Idle ");
       else            printf("| P%-3d ", gp[j]);
   }
   printf("|\n");
   for (j = 0; j < g; j++) printf("%-7d", gs[j]);
   printf("%d\n", ge[g - 1]);

   printf("\nProcess\t|AT\t|B1\t|B2\t|CT\t|Turnaround Time|Waiting Time\n\n");
   for (cnt = 0; cnt < n; cnt++) {
       int tt = ct[cnt] - at[cnt];
       int w = tt - bt[cnt] - bt2[cnt] - IO;
       tat += tt; wt += w;
       printf("P[%d]\t|%d\t|%d\t|%d\t|%d\t|\t%d\t|\t%d\n",
              cnt + 1, at[cnt], bt[cnt], bt2[cnt], ct[cnt], tt, w);
   }
   printf("\nAverage Waiting Time= %.2f\n", wt / n);
   printf("Avg Turnaround Time = %.2f\n", tat / n);
   return 0;
}
