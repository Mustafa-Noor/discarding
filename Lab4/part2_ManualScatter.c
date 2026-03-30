#include <stdio.h>      // for printf
#include <stdlib.h>     // for malloc
#include <mpi.h>        // MPI library

int main(int argc, char** argv) {

    int rank, size;
    int N = atoi(argv[1]);     // total elements
    int *array = NULL;         // full array (root only)
    int *local_array;          // chunk per process

    MPI_Init(&argc, &argv);    // initialize MPI
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // get rank
    MPI_Comm_size(MPI_COMM_WORLD, &size);   // get size

    int local_n = N / size;    // elements per process

    // allocate local buffer
    local_array = (int*) malloc(local_n * sizeof(int));

    // root initializes full array
    if (rank == 0) {
        array = (int*) malloc(N * sizeof(int));
        for (int i = 0; i < N; i++)
            array[i] = i;
    }

    MPI_Barrier(MPI_COMM_WORLD);   // sync before timing

    double start = MPI_Wtime();    // start time

    if (rank == 0) {

        // root sends chunks manually to each process
        for (int i = 1; i < size; i++) {

            // send portion of array to process i
            MPI_Send(&array[i * local_n], local_n, MPI_INT,
                     i, 0, MPI_COMM_WORLD);
        }

        // root copies its own portion
        for (int i = 0; i < local_n; i++)
            local_array[i] = array[i];

    } else {

        // each process receives its chunk
        MPI_Recv(local_array, local_n, MPI_INT,
                 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    double end = MPI_Wtime();      // end time

    // root prints timing
    if (rank == 0) {
        printf("Manual Scatter | N=%d | Time=%f\n", N, end - start);
    }

    // free memory
    if (rank == 0) free(array);
    free(local_array);

    MPI_Finalize();    // finalize MPI
    return 0;
}
