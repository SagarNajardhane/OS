#include <stdio.h>

int main() {
    int pages[50], frames[10];
    int n, f, i, j, k, pos, faults = 0;
    int found, farthest, index;

    // Input number of pages
    printf("Enter number of pages: ");
    scanf("%d", &n);

    // Input reference string
    printf("Enter reference string:\n");
    for(i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    // Input number of frames
    printf("Enter number of frames: ");
    scanf("%d", &f);

    // Initialize frames with -1
    for(i = 0; i < f; i++) {
        frames[i] = -1;
    }

    // Process each page
    for(i = 0; i < n; i++) {
        found = 0;

        // Check if page already exists (HIT)
        for(j = 0; j < f; j++) {
            if(frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        // If page not found (FAULT)
        if(found == 0) {
            pos = -1;
            farthest = i + 1;

            // Find the optimal page to replace
            for(j = 0; j < f; j++) {
                index = -1;

                // Find next use of frame[j]
                for(k = i + 1; k < n; k++) {
                    if(frames[j] == pages[k]) {
                        index = k;
                        break;
                    }
                }

                // If page is never used again
                if(index == -1) {
                    pos = j;
                    break;
                }

                // Find the farthest used page
                if(index > farthest) {
                    farthest = index;
                    pos = j;
                }
            }

            // If all pages will be used, replace farthest one
            if(pos == -1) {
                pos = 0;
            }

            frames[pos] = pages[i];
            faults++;
        }

        // Display frames after each step
        printf("\nAfter page %d: ", pages[i]);
        for(j = 0; j < f; j++) {
            if(frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }
    }

    // Output total page faults
    printf("\n\nTotal Page Faults = %d\n", faults);

    return 0;
}