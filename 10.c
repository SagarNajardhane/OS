#include<stdio.h> 
int main(){ 
    int frames[10] , pages[50], time[10]; 
    int i, j, f,n, faults= 0, flag; 
    printf("Enter number of pages: "); 
    scanf("%d", &n); 
    printf("Enter reference String : \n"); 
    for(i = 0; i<n; i++){ 
        scanf("%d",&pages[i]); 
    } 
    printf("Enter number of frames: "); 
    scanf("%d", &f); 
    for(i =0; i<f; i++){ 
        frames[i] = -1; 
        time[i]= -1; 
    } 
    printf("\nPage replacement Process: \n"); 
    for(i = 0; i<n; i++){ 
        flag = 0; 
        for(j=0; j<f; j++){ 
            if(frames[j] == pages[i]){ 
                flag = 1; 
                time[j] = i; 
                break; 
            } 
        } 
        if(flag == 0){ 
            int lru = 0; 
            for(j = 1; j<f; j++){ 
                if(time[j] < time[lru]){ 
                    lru = j; 
                } 
            } 
            frames[lru] = pages[i]; 
            time[lru] = i; 
            faults++; 
        } 
        for(j = 0; j<f; j++){ 
            if(frames[j] != -1){ 
                printf("%d\t", frames[j]); 
            } 
            else{ 
                printf("-\t"); 
            } 
        } 
        printf("\n"); 
    } 
    printf("\nTotal page faults = %d \n",faults); 
    return 0; 
} 