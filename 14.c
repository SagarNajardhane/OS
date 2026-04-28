#include <stdio.h>
#include <stdlib.h>

int main() {
    int requests[20], visited[20];
    int n, i, j, head;
    int total_seek = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter the request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
        visited[i] = 0; // mark all as not visited
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("\nSeek Sequence: %d", head);

    // Process all requests
    for(i = 0; i < n; i++) {
        int min = 9999;
        int index = -1;

        // Find closest unvisited request
        for(j = 0; j < n; j++) {
            if(visited[j] == 0) {
                int distance = abs(head - requests[j]);

                if(distance < min) {
                    min = distance;
                    index = j;
                }
            }
        }

        // Move head to selected request
        visited[index] = 1;
        total_seek += min;
        head = requests[index];

        printf(" -> %d", head);
    }

    printf("\nTotal Seek Time: %d\n", total_seek);

    return 0;
}