#include <stdio.h>
#include <mpi.h>

int main(){

    MPI_Init(NULL , NULL);

    int rank , comm_sz;
    int array_sz = 12;
    int numbers[12] = {10,20,30,40,50,60,70,80,90,100,110,120};

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    int n = array_sz / comm_sz;
    int rem = array_sz % comm_sz;

    int sendcounts[comm_sz];
    int displs[comm_sz];

    int start = 0;

    for(int p = 0; p < comm_sz; p++){

        sendcounts[p] = n;

        if(p < rem){
            sendcounts[p]++;
        }

        displs[p] = start;
        start += sendcounts[p];
    }

    int local[sendcounts[rank]];

    MPI_Scatterv(numbers , sendcounts , displs , MPI_INT , local , sendcounts[rank] , MPI_INT , 0 , MPI_COMM_WORLD);


    int local_sum =0 ;
    for(int i=0; i<sendcounts[rank]; i++){
        local_sum += local[i];
    }

    printf("process %d local sum = %d\n" , rank , local_sum);
    

    int all_sums[comm_sz];

    MPI_Gather(&local_sum , 1 , MPI_INT , all_sums , 1 , MPI_INT , 0 , MPI_COMM_WORLD);

    if(rank == 0){

        int total_sum = 0;

        for(int p = 0; p < comm_sz ; p++){
            
            total_sum += all_sums[p];
        }
        
        printf("Master node total sum = %d\n" , total_sum);

    }
        
    MPI_Finalize();
    return 0;
}
