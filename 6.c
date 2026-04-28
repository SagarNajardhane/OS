#include <stdio.h>

struct Process {
    int id;
    int arrival;
    int burst;
    int completion;
    int turnaround;
    int waiting;
};

int main() {
    struct Process p[20], temp;
    int n, i, j;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input
    for(i = 0; i < n; i++) {
        p[i].id = i + 1;
        printf("Enter arrival time and burst time for Process %d: ", p[i].id);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
    }

    // Sort by arrival time (bubble sort)
    for(i = 0; i < n - 1; i++) {
        for(j = i + 1; j < n; j++) {
            if(p[i].arrival > p[j].arrival) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Calculate completion time
    p[0].completion = p[0].arrival + p[0].burst;

    for(i = 1; i < n; i++) {
        if(p[i-1].completion < p[i].arrival) {
            // CPU idle
            p[i].completion = p[i].arrival + p[i].burst;
        } else {
            p[i].completion = p[i-1].completion + p[i].burst;
        }
    }

    // Calculate TAT and WT
    for(i = 0; i < n; i++) {
        p[i].turnaround = p[i].completion - p[i].arrival;
        p[i].waiting = p[i].turnaround - p[i].burst;
    }

    // Output
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for(i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
            p[i].id, p[i].arrival, p[i].burst,
            p[i].completion, p[i].turnaround, p[i].waiting);
    }

    // Average calculation
    float totalTAT = 0, totalWT = 0;
    for(i = 0; i < n; i++) {
        totalTAT += p[i].turnaround;
        totalWT += p[i].waiting;
    }

    printf("\nAverage Turnaround Time = %.2f", totalTAT / n);
    printf("\nAverage Waiting Time = %.2f\n", totalWT / n);

    return 0;
}