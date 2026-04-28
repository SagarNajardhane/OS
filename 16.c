#include <stdio.h>

int main() {
    int req[20], n, head;
    int i, j, temp;
    int total_seek = 0;

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request queue:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &req[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    // Step 1: Sort the request array (Bubble Sort)
    for(i = 0; i < n - 1; i++) {
        for(j = 0; j < n - i - 1; j++) {
            if(req[j] > req[j + 1]) {
                temp = req[j];
                req[j] = req[j + 1];
                req[j + 1] = temp;
            }
        }
    }

    // Step 2: Find position of head
    int index;
    for(i = 0; i < n; i++) {
        if(head < req[i]) {
            index = i;
            break;
        }
    }

    printf("\nSeek Sequence: ");

    // Step 3: Move right (higher values)
    for(i = index; i < n; i++) {
        printf("%d ", req[i]);
        total_seek += (head > req[i]) ? (head - req[i]) : (req[i] - head);
        head = req[i];
    }

    // Step 4: Jump to lowest request (C-LOOK behavior)
    for(i = 0; i < index; i++) {
        printf("%d ", req[i]);
        total_seek += (head > req[i]) ? (head - req[i]) : (req[i] - head);
        head = req[i];
    }

    printf("\nTotal Seek Time = %d\n", total_seek);

    return 0;
}