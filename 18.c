#include <stdio.h>

int main() {
    int req[20], n, head;
    int i, j, temp;
    int total_seek = 0;
    int disk_size;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size (max track number): ");
    scanf("%d", &disk_size);

    // Step 1: Sort the request queue (ascending)
    for(i = 0; i < n - 1; i++) {
        for(j = 0; j < n - i - 1; j++) {
            if(req[j] > req[j + 1]) {
                temp = req[j];
                req[j] = req[j + 1];
                req[j + 1] = temp;
            }
        }
    }

    // Step 2: Find position where head fits
    int pos;
    for(i = 0; i < n; i++) {
        if(head < req[i]) {
            pos = i;
            break;
        }
    }

    printf("\nSeek Sequence:\n");

    // Step 3: Move right (towards higher tracks)
    for(i = pos; i < n; i++) {
        printf("%d -> ", req[i]);
        total_seek += (req[i] > head) ? (req[i] - head) : (head - req[i]);
        head = req[i];
    }

    // Step 4: Move to end of disk
    total_seek += (disk_size - 1 - head);
    head = disk_size - 1;

    // Step 5: Jump to beginning (0)
    total_seek += (disk_size - 1);
    head = 0;

    // Step 6: Continue from start to remaining requests
    for(i = 0; i < pos; i++) {
        printf("%d -> ", req[i]);
        total_seek += (req[i] > head) ? (req[i] - head) : (head - req[i]);
        head = req[i];
    }

    printf("End");

    printf("\nTotal Seek Time = %d\n", total_seek);

    return 0;
}