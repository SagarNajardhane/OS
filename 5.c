#include <stdio.h>

struct Process {
    int id;
    int arrival;
    int burst;
    int remaining;
    int completion;
    int turnaround;
    int waiting;
};

int main() {
    int n, i, time = 0, completed = 0;
    struct Process p[20];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input
    for(i = 0; i < n; i++) {
        printf("Enter Arrival Time and Burst Time for P%d: ", i+1);
        scanf("%d %d", &p[i].arrival, &p[i].burst);
        p[i].id = i + 1;
        p[i].remaining = p[i].burst;
    }

    int min_index;
    
    // Process until all complete
    while(completed < n) {
        min_index = -1;

        // Find process with minimum remaining time
        for(i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].remaining > 0) {
                if(min_index == -1 || p[i].remaining < p[min_index].remaining) {
                    min_index = i;
                }
            }
        }

        // If no process is available
        if(min_index == -1) {
            time++;
            continue;
        }

        // Execute for 1 unit time
        p[min_index].remaining--;
        time++;

        // If process finishes
        if(p[min_index].remaining == 0) {
            completed++;
            p[min_index].completion = time;
            p[min_index].turnaround = p[min_index].completion - p[min_index].arrival;
            p[min_index].waiting = p[min_index].turnaround - p[min_index].burst;
        }
    }

    // Output
    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

    float total_tat = 0, total_wt = 0;

    for(i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
            p[i].id,
            p[i].arrival,
            p[i].burst,
            p[i].completion,
            p[i].turnaround,
            p[i].waiting);

        total_tat += p[i].turnaround;
        total_wt += p[i].waiting;
    }

    printf("\nAverage Turnaround Time = %.2f", total_tat / n);
    printf("\nAverage Waiting Time = %.2f\n", total_wt / n);

    return 0;
}