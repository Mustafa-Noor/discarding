#include <stdio.h>
#include <mpi.h>

int main(int argc, char** argv) {

    int rank, size;
    int data;
    double start_time, end_time, total_time;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        data = 1000;
        printf("Process %d broadcasting value %d\n", rank, data);
    }

    MPI_Barrier(MPI_COMM_WORLD);   // synchronize before timing
    start_time = MPI_Wtime();

    MPI_Bcast(&data, 1, MPI_INT, 0, MPI_COMM_WORLD);

    end_time = MPI_Wtime();

    printf("Process %d received data = %d\n", rank, data);

    MPI_Barrier(MPI_COMM_WORLD);   // wait until all processes finish printing

    if (rank == 0) {
        total_time = end_time - start_time;
        printf("\nStart Time: %f\n", start_time);
        printf("End Time: %f\n", end_time);
        printf("Total Communication Time: %f seconds\n", total_time);
    }

    MPI_Finalize();
    return 0;
}
