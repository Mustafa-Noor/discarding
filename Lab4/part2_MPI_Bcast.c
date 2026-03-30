#include <stdio.h>      // for printf
#include <stdlib.h>     // for malloc, atoi
#include <mpi.h>        // MPI library

int main(int argc, char** argv) {

    int rank, size;              // rank = process ID, size = total processes
    int n = atoi(argv[1]);       // message size passed from command line
    int *data;                   // pointer for array

    MPI_Init(&argc, &argv);      // initialize MPI

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // get process rank
    MPI_Comm_size(MPI_COMM_WORLD, &size);   // get total processes

    data = (int*) malloc(n * sizeof(int)); // allocate array of size n

    // only root initializes data
    if (rank == 0) {
        for (int i = 0; i < n; i++)
            data[i] = i;         // fill array with values
    }

    MPI_Barrier(MPI_COMM_WORLD); // synchronize all processes before timing

    double start = MPI_Wtime();  // start time

    // broadcast data from root (rank 0) to all processes
    MPI_Bcast(data, n, MPI_INT, 0, MPI_COMM_WORLD);

    double end = MPI_Wtime();    // end time

    // only root prints timing result
    if (rank == 0) {
        printf("MPI_Bcast | Processes: %d | Size: %d | Time: %f\n",
               size, n, end - start);
    }

    free(data);                  // free allocated memory

    MPI_Finalize();              // end MPI

    return 0;
}
