#include <stdio.h>

int main() {
    int pages[50], frames[10];
    int n, f, i, j;
    int pageFaults = 0;
    int index = 0;   // Points to the frame to be replaced (FIFO)

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter the page reference string:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    // Initialize all frames to -1 (empty)
    for(i = 0; i < f; i++) {
        frames[i] = -1;
    }

    printf("\nPage\tFrames\n");

    for(i = 0; i < n; i++) {
        int found = 0;

        // Check if page already exists in frames
        for(j = 0; j < f; j++) {
            if(frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        // If page not found → Page Fault
        if(found == 0) {
            frames[index] = pages[i];   // Replace using FIFO
            index = (index + 1) % f;    // Move index circularly
            pageFaults++;
        }

        // Display current frame status
        printf("%d\t", pages[i]);
        for(j = 0; j < f; j++) {
            if(frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
        printf("\n");
    }

    printf("\nTotal Page Faults = %d\n", pageFaults);

    return 0;
}