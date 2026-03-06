#include <stdio.h>

int main() {
    int n, i;
    char pid[20][10];
    int at[20], bt[20], rt[20];
    int wt[20], tat[20], ct[20];
    int time = 0, completed = 0;
    float avg_wt = 0, avg_tat = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter PID | ArrivalTime | BurstTime:\n");

    for(i = 0; i < n; i++) {
        scanf("%s %d %d", pid[i], &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    while(completed < n) {
        int min = 100000, shortest = -1;

        for(i = 0; i < n; i++) {
            if(at[i] <= time && rt[i] > 0 && rt[i] < min) {
                min = rt[i];
                shortest = i;
            }
        }

        if(shortest == -1) {
            time++;
            continue;
        }

        rt[shortest]--;
        time++;

        if(rt[shortest] == 0) {
            completed++;
            ct[shortest] = time;
            tat[shortest] = ct[shortest] - at[shortest];
            wt[shortest] = tat[shortest] - bt[shortest];

            avg_wt += wt[shortest];
            avg_tat += tat[shortest];
        }
    }

    printf("\nWaiting Time:\n");
    for(i = 0; i < n; i++)
        printf("%s %d\n", pid[i], wt[i]);

    printf("\nTurnaround Time:\n");
    for(i = 0; i < n; i++)
        printf("%s %d\n", pid[i], tat[i]);

    printf("\nAverage Waiting Time: %.1f\n", avg_wt/n);
    printf("Average Turnaround Time: %.1f\n", avg_tat/n);

    return 0;
}