#include <stdio.h>

int main() {
    int requests[20], n, head;
    int i, j, temp;
    int seek_time = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    // Step 1: Sort the requests (Bubble Sort)
    for(i = 0; i < n-1; i++) {
        for(j = 0; j < n-i-1; j++) {
            if(requests[j] > requests[j+1]) {
                temp = requests[j];
                requests[j] = requests[j+1];
                requests[j+1] = temp;
            }
        }
    }

    // Step 2: Find position of head
    int pos;
    for(i = 0; i < n; i++) {
        if(head < requests[i]) {
            pos = i;
            break;
        }
    }

    // Step 3: Move towards right first
    printf("\nSeek Sequence: ");

    // Right side
    for(i = pos; i < n; i++) {
        printf("%d ", requests[i]);
        seek_time += (requests[i] - head);
        head = requests[i];
    }

    // Left side (reverse direction)
    for(i = pos - 1; i >= 0; i--) {
        printf("%d ", requests[i]);
        seek_time += (head - requests[i]);
        head = requests[i];
    }

    printf("\nTotal Seek Time = %d\n", seek_time);

    return 0;
}