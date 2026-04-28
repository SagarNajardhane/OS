#include <stdio.h>

struct Process {
    int id;
    int arrival;
    int burst;
    int completion;
    int turnaround;
    int waiting;
    int done;   // 0 = not executed, 1 = executed
};

int main() {
    int n, i, time = 0, completed = 0, min_index;
    struct Process p[20];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input
    for(i = 0; i < n; i++) {
        printf("\nProcess %d\n", i + 1);
        p[i].id = i + 1;

        printf("Arrival Time: ");
        scanf("%d", &p[i].arrival);

        printf("Burst Time: ");
        scanf("%d", &p[i].burst);

        p[i].done = 0;
    }

    // Scheduling
    while(completed < n) {
        int min_burst = 9999;
        min_index = -1;

        // Find process with minimum burst time among arrived processes
        for(i = 0; i < n; i++) {
            if(p[i].arrival <= time && p[i].done == 0) {
                if(p[i].burst < min_burst) {
                    min_burst = p[i].burst;
                    min_index = i;
                }
            }
        }

        // If no process is available, increment time
        if(min_index == -1) {
            time++;
        } else {
            // Execute process
            time += p[min_index].burst;
            p[min_index].completion = time;
            p[min_index].turnaround = p[min_index].completion - p[min_index].arrival;
            p[min_index].waiting = p[min_index].turnaround - p[min_index].burst;
            p[min_index].done = 1;

            completed++;
        }
    }

    // Output
    printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");
    for(i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id,
               p[i].arrival,
               p[i].burst,
               p[i].completion,
               p[i].turnaround,
               p[i].waiting);
    }

    return 0;
}