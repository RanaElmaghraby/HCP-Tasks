# include <stdio.h>
# include <mpi.h>

int main(){

    MPI_Init(NULL , NULL);
    
    int com_sz , rank , received_msg , send_msg;

    
    MPI_Comm_size(MPI_COMM_WORLD , &com_sz);
    MPI_Comm_rank(MPI_COMM_WORLD , &rank);


    int next_process = (rank+1) % com_sz ;
    int prev_process = ( rank - 1 + com_sz ) % com_sz ;

    send_msg = rank;



    if(rank == 0){
      MPI_Send(&send_msg , 1 , MPI_INT , next_process , 0 , MPI_COMM_WORLD);
      MPI_Recv(&received_msg , 1 , MPI_INT , prev_process , 0 , MPI_COMM_WORLD , MPI_STATUS_IGNORE);
    }


    else {

      MPI_Recv(&received_msg , 1 , MPI_INT , prev_process , 0 , MPI_COMM_WORLD , MPI_STATUS_IGNORE);
      MPI_Send(&send_msg , 1 , MPI_INT , next_process , 0 , MPI_COMM_WORLD);
      
    }

    printf("Rank %d sent %d to %d and received %d from %d\n",
    rank, send_msg, next_process, received_msg, prev_process);


    MPI_Finalize();
    return 0;
}