#include <stdio.h>

int main() {
    int req[20], n, head;
    int i, j, temp;
    int total_seek = 0;
    int direction;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter direction (0 = left, 1 = right): ");
    scanf("%d", &direction);

    // Step 1: Sort the request array
    for(i = 0; i < n-1; i++) {
        for(j = i+1; j < n; j++) {
            if(req[i] > req[j]) {
                temp = req[i];
                req[i] = req[j];
                req[j] = temp;
            }
        }
    }

    int index;
    // Find index of first request greater than head
    for(i = 0; i < n; i++) {
        if(req[i] >= head) {
            index = i;
            break;
        }
    }

    printf("\nSeek Sequence: ");

    // If direction is right
    if(direction == 1) {
        // Move right
        for(i = index; i < n; i++) {
            printf("%d ", req[i]);
            total_seek += (req[i] - head >= 0) ? (req[i] - head) : (head - req[i]);
            head = req[i];
        }

        // Move to end (assume disk size = 199)
        total_seek += (199 - head);
        head = 199;

        // Reverse direction (left)
        for(i = index - 1; i >= 0; i--) {
            printf("%d ", req[i]);
            total_seek += (head - req[i] >= 0) ? (head - req[i]) : (req[i] - head);
            head = req[i];
        }
    }
    else {
        // Move left
        for(i = index - 1; i >= 0; i--) {
            printf("%d ", req[i]);
            total_seek += (head - req[i] >= 0) ? (head - req[i]) : (req[i] - head);
            head = req[i];
        }

        // Move to start (0)
        total_seek += head;
        head = 0;

        // Reverse direction (right)
        for(i = index; i < n; i++) {
            printf("%d ", req[i]);
            total_seek += (req[i] - head >= 0) ? (req[i] - head) : (head - req[i]);
            head = req[i];
        }
    }

    printf("\nTotal Seek Time: %d\n", total_seek);

    return 0;
}