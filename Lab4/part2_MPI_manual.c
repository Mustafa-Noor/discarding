#include <stdio.h>      // for printf
#include <stdlib.h>     // for malloc, atoi
#include <mpi.h>        // MPI library

int main(int argc, char** argv) {

    int rank, size;              // rank = process ID, size = total processes
    int n = atoi(argv[1]);       // message size
    int *data;                   // array pointer

    MPI_Init(&argc, &argv);      // initialize MPI

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // get rank
    MPI_Comm_size(MPI_COMM_WORLD, &size);   // get number of processes

    data = (int*) malloc(n * sizeof(int)); // allocate array

    // only root initializes the data
    if (rank == 0) {
        for (int i = 0; i < n; i++)
            data[i] = i;
    }

    MPI_Barrier(MPI_COMM_WORLD); // sync before timing

    double start = MPI_Wtime();  // start timer

    if (rank == 0) {

        // root sends data to each process one by one
        for (int i = 1; i < size; i++) {
            MPI_Send(data, n, MPI_INT, i, 0, MPI_COMM_WORLD);
        }

    } else {

        // each process receives data from root
        MPI_Recv(data, n, MPI_INT, 0, 0,
                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    double end = MPI_Wtime();    // end timer

    // print time from root
    if (rank == 0) {
        printf("Manual Send | Processes: %d | Size: %d | Time: %f\n",
               size, n, end - start);
    }

    free(data);                  // free memory

    MPI_Finalize();              // end MPI

    return 0;
}
