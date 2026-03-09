#include <stdio.h>
#include <string.h>

struct Process {
    char pid[10];
    int at, bt, pr;
    int rt;
    int ct, wt, tat;
};

int main() {
    int n, i, time = 0, completed = 0, maxp, idx;
    float avgwt = 0, avgtat = 0;

    printf("Enter number of processes:\n");
    scanf("%d", &n);

    struct Process p[n];

    for(i = 0; i < n; i++) {
        scanf("%s %d %d %d", p[i].pid, &p[i].at, &p[i].bt, &p[i].pr);
        p[i].rt = p[i].bt;
    }

    while(completed < n) {
        maxp = -1;
        idx = -1;

        for(i = 0; i < n; i++) {
            if(p[i].at <= time && p[i].rt > 0) {
                if(p[i].pr > maxp) {
                    maxp = p[i].pr;
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            p[idx].rt--;
            time++;

            if(p[idx].rt == 0) {
                p[idx].ct = time;
                p[idx].tat = p[idx].ct - p[idx].at;
                p[idx].wt = p[idx].tat - p[idx].bt;

                avgwt += p[idx].wt;
                avgtat += p[idx].tat;

                completed++;
            }
        } else {
            time++;
        }
    }

    printf("\nWaiting Time:\n");
    for(i = 0; i < n; i++) {
        printf("%s %d\n", p[i].pid, p[i].wt);
    }

    printf("Turnaround Time:\n");
    for(i = 0; i < n; i++) {
        printf("%s %d\n", p[i].pid, p[i].tat);
    }

    printf("Average Waiting Time: %.2f\n", avgwt/n);
    printf("Average Turnaround Time: %.2f\n", avgtat/n);

    return 0;
}