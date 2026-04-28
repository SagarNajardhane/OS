#include <stdio.h> 
#include <unistd.h> 
#include <sys/types.h> 
#include <sys/wait.h> 
 
int main() { 
    int n, i, j, temp; 
    int arr[20]; 
    pid_t p; 
 
    printf("Enter number of elements: "); 
    scanf("%d", &n); 
 
    printf("Enter elements:\n"); 
    for(i = 0; i < n; i++) { 
        scanf("%d", &arr[i]); 
    } 
 
    printf("\nBefore fork PID=%d PPID=%d\n", getpid(), getppid()); 
 

    p = fork(); 
 
    if(p == 0) { 
        // Child process 
        printf("\nChild Process: Ascending Order\n"); 
 
        for(i = 0; i < n - 1; i++) { 
            for(j = 0; j < n - i - 1; j++) { 
                if(arr[j] > arr[j + 1]) { 
                    temp = arr[j]; 
                    arr[j] = arr[j + 1]; 
                    arr[j + 1] = temp; 
                } 
            } 
        } 
        printf("Sorted Array (Ascending): "); 
        for(i = 0; i < n; i++) { 
            printf("%d ", arr[i]); 
        } 
        printf("\nChild PID=%d PPID=%d\n", getpid(), getppid()); 
    } 
    else { 
        // Parent process 
        wait(NULL); 
        printf("\nParent Process: Descending Order\n"); 
        for(i = 0; i < n - 1; i++) { 
            for(j = 0; j < n - i - 1; j++) { 
                if(arr[j] < arr[j + 1]) { 
                    temp = arr[j]; 
                    arr[j] = arr[j + 1]; 
                    arr[j + 1] = temp; 
                } 
            } 
        } 
        printf("Sorted Array (Descending): "); 
        for(i = 0; i < n; i++) { 
            printf("%d ", arr[i]); 
        } 
        printf("\nParent PID=%d PPID=%d\n", getpid(), getppid()); 
    } 
    return 0; 
}