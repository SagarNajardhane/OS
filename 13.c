#include <stdio.h>

int main() {
    int requests[50], n, i;
    int head, total_seek = 0, distance;

    // Input number of requests (at least 15)
    printf("Enter number of disk requests (>=15): ");
    scanf("%d", &n);

    // Input request queue
    printf("Enter the disk requests:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
    }

    // Input initial head position
    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("\nSeek Sequence:\n");

    // FCFS Scheduling
    for(i = 0; i < n; i++) {
        printf("%d -> ", requests[i]);

        // Calculate distance
        if(head > requests[i])
            distance = head - requests[i];
        else
            distance = requests[i] - head;

        total_seek = total_seek + distance;

        // Move head
        head = requests[i];
    }

    printf("End");

    // Output total seek time
    printf("\nTotal Seek Time = %d\n", total_seek);

    return 0;
}