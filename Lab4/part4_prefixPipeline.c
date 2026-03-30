#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    int value, prefix_sum;
    MPI_Status status;
    double start_time, end_time;

    MPI_Init(&argc, &argv);                     
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);       
    MPI_Comm_size(MPI_COMM_WORLD, &size);       

    value = rank + 1;                           
    prefix_sum = value;                         

    // Synchronize processes before starting the timer
    MPI_Barrier(MPI_COMM_WORLD);
    start_time = MPI_Wtime();

    if (rank != 0) {
        // Receive accumulated sum from previous process
        MPI_Recv(&prefix_sum, 1, MPI_INT, rank - 1, 0,
                 MPI_COMM_WORLD, &status);

        prefix_sum += value;                    
    }

    if (rank != size - 1) {
        // Send accumulated sum to next process
        MPI_Send(&prefix_sum, 1, MPI_INT, rank + 1, 0,
                 MPI_COMM_WORLD);
    }

    // Ensure all processes have finished before taking the end time
    MPI_Barrier(MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    // Only one process usually prints the total time to avoid clutter
    if (rank == 0) {
        printf("Execution Time: %f seconds\n", end_time - start_time);
    }

    printf("Process %d: prefix sum = %d\n", rank, prefix_sum);

    MPI_Finalize();                             
    return 0;
}
