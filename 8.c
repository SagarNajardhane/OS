#include <stdio.h>

struct Process {
    int id;
    int arrival;
    int burst;
    int priority;
    int completion;
    int turnaround;
    int waiting;
    int done;
};

int main() {
    int n, i, time = 0, completed = 0;
    struct Process p[10];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input
    for(i = 0; i < n; i++) {
        printf("\nProcess %d\n", i+1);
        p[i].id = i+1;
        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival);
        printf("Burst Time: ");
        scanf("%d", &p[i].burst);
        printf("Priority: ");
        scanf("%d", &p[i].priority);
        p[i].done = 0;
    }

    // Scheduling
    while(completed < n) {
        int idx = -1;
        int highest_priority = 9999;

        for(i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].done == 0) {
                if(p[i].priority < highest_priority) {
                    highest_priority = p[i].priority;
                    idx = i;
                }
            }
        }

        if(idx != -1) {
            time += p[idx].burst;
            p[idx].completion = time;
            p[idx].turnaround = p[idx].completion - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            p[idx].done = 1;
            completed++;
        } else {
            time++; // CPU idle
        }
    }

    // Output
    float totalTAT = 0, totalWT = 0;

    printf("\nID\tAT\tBT\tPR\tCT\tTAT\tWT\n");
    for(i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            p[i].id, p[i].arrival, p[i].burst, p[i].priority,
            p[i].completion, p[i].turnaround, p[i].waiting);

        totalTAT += p[i].turnaround;
        totalWT += p[i].waiting;
    }

    printf("\nAverage Turnaround Time = %.2f", totalTAT/n);
    printf("\nAverage Waiting Time = %.2f\n", totalWT/n);

    return 0;
}