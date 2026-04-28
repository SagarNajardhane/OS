#include <stdio.h>

struct Process {
    int id;
    int arrival;
    int burst;
    int priority;
    int remaining;
    int completion;
    int turnaround;
    int waiting;
};

int main() {
    struct Process p[20];
    int n, i;
    int time = 0, completed = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input
    for(i = 0; i < n; i++) {
        p[i].id = i + 1;

        printf("\nProcess %d\n", p[i].id);
        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival);

        printf("Burst Time: ");
        scanf("%d", &p[i].burst);

        printf("Priority (lower number = higher priority): ");
        scanf("%d", &p[i].priority);

        p[i].remaining = p[i].burst;
    }

    // Scheduling
    while(completed < n) {
        int highest = -1;
        int min_priority = 9999;

        // Find highest priority process
        for(i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(p[i].priority < min_priority) {
                    min_priority = p[i].priority;
                    highest = i;
                }
            }
        }

        if(highest == -1) {
            time++; // CPU idle
        } else {
            p[highest].remaining--; // execute 1 unit

            if(p[highest].remaining == 0) {
                completed++;
                p[highest].completion = time + 1;
                p[highest].turnaround = p[highest].completion - p[highest].arrival;
                p[highest].waiting = p[highest].turnaround - p[highest].burst;
            }
            time++;
        }
    }

    // Output
    printf("\nP\tAT\tBT\tPR\tCT\tTAT\tWT\n");

    float total_wt = 0, total_tat = 0;

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id,
               p[i].arrival,
               p[i].burst,
               p[i].priority,
               p[i].completion,
               p[i].turnaround,
               p[i].waiting);

        total_wt += p[i].waiting;
        total_tat += p[i].turnaround;
    }

    printf("\nAverage Waiting Time = %.2f", total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);

    return 0;
}