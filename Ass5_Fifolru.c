#include <stdio.h>

int pages[50], n, f;             /* reference string, its length, number of frames */

/* print one row: page, frames, HIT/FAULT */
void show(int fr[], int page, int hit)
{
    int k;
    printf("%d\t", page);
    for (k = 0; k < f; k++) {
        if (fr[k] == -1) printf("- ");
        else              printf("%d ", fr[k]);
    }
    printf("\t%s\n", hit ? "HIT" : "FAULT");
}

/* ---------- FIFO ---------- */
void fifo()
{
    int fr[10], i, k, hit, faults = 0, next = 0;
    for (i = 0; i < f; i++) fr[i] = -1;          /* all frames empty */

    printf("\nFIFO\nPage\tFrames\tResult\n");
    for (i = 0; i < n; i++) {
        hit = 0;
        for (k = 0; k < f; k++)                     /* is page already in memory? */
            if (fr[k] == pages[i]) hit = 1;

        if (!hit) {                                 /* fault: replace the oldest */
            fr[next] = pages[i];
            next = (next + 1) % f;
            faults++;
        }
        show(fr, pages[i], hit);
    }
    printf("Faults = %d, Hits = %d\n", faults, n - faults);
}

/* ---------- OPTIMAL ---------- */
void optimal()
{
    int fr[10], i, j, k, hit, pos, far, faults = 0;
    for (i = 0; i < f; i++) fr[i] = -1;

    printf("\nOPTIMAL\nPage\tFrames\tResult\n");
    for (i = 0; i < n; i++) {
        hit = 0;
        for (k = 0; k < f; k++)
            if (fr[k] == pages[i]) hit = 1;

        if (!hit) {
               pos = -1;
               for (k = 0; k < f; k++)              /* use empty frame if any */
                   if (fr[k] == -1) { pos = k; break; }

               if (pos == -1) {                     /* full: find page used farthest in future */
                   far = -1;
                   for (k = 0; k < f; k++) {
                       for (j = i + 1; j < n; j++) /* find next use of fr[k] */
                           if (pages[j] == fr[k]) break;
                       if (j > far) { far = j; pos = k; }   /* j == n means never used again */
                   }
               }
               fr[pos] = pages[i];
               faults++;
           }
           show(fr, pages[i], hit);
    }
    printf("Faults = %d, Hits = %d\n", faults, n - faults);
}

/* ---------- LRU ---------- */
void lru()
{
    int fr[10], last[10], i, k, hit, pos, faults = 0;
    for (i = 0; i < f; i++) { fr[i] = -1; last[i] = -1; }

    printf("\nLRU\nPage\tFrames\tResult\n");
    for (i = 0; i < n; i++) {
        hit = 0;
        for (k = 0; k < f; k++)
            if (fr[k] == pages[i]) { hit = 1; last[k] = i; }      /* update last used time */

           if (!hit) {
               pos = 0;                              /* pick frame with smallest last-used time */
               for (k = 1; k < f; k++)               /* (empty frames have -1, so they go first) */
                   if (last[k] < last[pos]) pos = k;
               fr[pos] = pages[i];
               last[pos] = i;
               faults++;
           }
           show(fr, pages[i], hit);
    }
    printf("Faults = %d, Hits = %d\n", faults, n - faults);
}

int main()
{
    int i, ch;
    printf("Enter number of pages: ");
    scanf("%d", &n);
    printf("Enter reference string: ");
    for (i = 0; i < n; i++) scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &f);

    do {
        printf("\n1.FIFO 2.Optimal 3.LRU       4.Exit\nChoice: ");
        scanf("%d", &ch);
        if (ch == 1) fifo();
        else if (ch == 2) optimal();
        else if (ch == 3) lru();
    } while (ch != 4);
    return 0;
}
