#include <stdio.h>
#include <stdlib.h> 

typedef struct job {
    int id;              // job # (1..n)
    int length;          // # of days to take to finish this job
    int fine;            // dollars per day delayed before staring on the job
} Job;

/*-----------------------------------------------------------------*/
int InWeightOrder(const void *A, const void *B)
{
    const Job *pA = (const Job *)A, *pB = (const Job *)B;
    int a, b;

    a = (pA->fine * pB->length);
    b = (pB->fine * pA->length);
    
    if (a == b) // so consistent when equal (fall back on job order)
        return (pA->id < pB->id) ? -1 : 1;
    return (a > b) ? -1 : 1;
}
/*-----------------------------------------------------------------*/
int 
main()
{
    Job *pjobs;
    int i, n;
    
    if (scanf("%d\n", &n) != 1) {
        fprintf(stderr, "Error in input\n");
        return -1;
    }

    pjobs = malloc(n *sizeof(Job));
    if (pjobs == NULL) {
        fprintf(stderr, "malloc() failed\n");
        return -1;
    }

    // get the input
    for (i = 0; i < n; i++) {
        if (scanf("%d %d\n", 
                  &pjobs[i].length, &pjobs[i].fine) != 2)
            break;  
        pjobs[i].id = i + 1; 
    }
    if (i != n) {
        fprintf(stderr, "wrong input!\n");
        free(pjobs);
        return -1;
    }

        // Sort the jobs according to their weight order (fine/length ratio)
    qsort(pjobs,n,sizeof(Job),InWeightOrder);

    // Print the job IDs in the order they should be executed
    for(int i=0;i<n;i++){
        printf("%d", pjobs[i].id );
        if(i!=n-1){ // Print a space between IDs, but not after the last one
          printf(" ");
        }
    }
    printf("\n");

    // If there is only one job, there will be no fine since it starts immediately
    if(n==1){
        printf("TotalFine:%d\n",0);
    }else{
        long long days=0;   // Keeps track of total days passed after finishing previous jobs
        long long fines=0;  // Accumulates the total fine

        // Calculate total fine for the schedule
        // Each next job's fine is multiplied by the number of days delayed before it starts
        for(int i=0;i<n-1;i++){
            days+= pjobs[i].length;                 // Add the duration of the current job
            fines+=  days * (pjobs[i+1].fine);      // Add fine for the next job waiting those days
        }

        // Print the total accumulated fine
        printf("Total Fine:%lld\n",fines);
    }


}