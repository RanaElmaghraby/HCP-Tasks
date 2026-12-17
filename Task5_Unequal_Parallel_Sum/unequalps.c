#include<stdio.h>
#include<mpi.h>

int main(){

    MPI_Init(NULL , NULL);

    int rank , comm_sz;
    int arr[6] = {0,1,2,3,4,5};

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    int n = 6 / comm_sz;
    int rem = 6 % comm_sz;

    int sendcounts[comm_sz];
    int displs[comm_sz];

    int start = 0;

    for(int p=0 ; p<comm_sz ; p++){

        sendcounts[p] = n;

        if(p < rem){
            sendcounts[p]++;
        }

        displs[p] = start;
        start += sendcounts[p];
    }


    if(rank == 0){

        for(int i=1 ; i<comm_sz ; i++){

            MPI_Send(&arr[displs[i]], sendcounts[i] , MPI_INT , i , 0 , MPI_COMM_WORLD);
        }




        int total_sum = 0;
        int local_sum;

        for (int i=0 ; i<sendcounts[0] ; i++){
                total_sum += arr[i];
            }




        for(int i=1 ; i<comm_sz ; i++){
                MPI_Recv(&local_sum , 1 , MPI_INT , i , 0 , MPI_COMM_WORLD , MPI_STATUS_IGNORE);
                total_sum += local_sum;
            }

        printf("Total Sum = %d\n", total_sum);
    }
    


    else{

        int local_arr[sendcounts[rank]];
        int local_sum =0;

        MPI_Recv(local_arr , sendcounts[rank] , MPI_INT , 0 , 0 , MPI_COMM_WORLD , MPI_STATUS_IGNORE);
        for(int i=0 ; i<sendcounts[rank] ; i++){
            local_sum += local_arr[i];
        }


        MPI_Send(&local_sum , 1 , MPI_INT , 0 , 0 , MPI_COMM_WORLD);

    }

    MPI_Finalize();
    return 0;
}
