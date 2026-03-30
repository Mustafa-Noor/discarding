#include <stdio.h>      // for printf
#include <stdlib.h>     // for malloc
#include <mpi.h>        // MPI library

int main(int argc, char** argv) {

    int rank, size;
    int N = atoi(argv[1]);     // total number of elements
    int *array = NULL;         // full array (only at root)
    int *local_array;          // chunk for each process

    MPI_Init(&argc, &argv);    // initialize MPI
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // get rank
    MPI_Comm_size(MPI_COMM_WORLD, &size);   // get total processes

    int local_n = N / size;    // elements per process

    // allocate local array for each process
    local_array = (int*) malloc(local_n * sizeof(int));

    // root initializes full array
    if (rank == 0) {
        array = (int*) malloc(N * sizeof(int));
        for (int i = 0; i < N; i++)
            array[i] = i;      // fill with values
    }

    MPI_Barrier(MPI_COMM_WORLD);   // sync before timing

    double start = MPI_Wtime();    // start time

    // scatter data from root to all processes
    MPI_Scatter(array, local_n, MPI_INT,
                local_array, local_n, MPI_INT,
                0, MPI_COMM_WORLD);

    double end = MPI_Wtime();      // end time

    // only root prints time
    if (rank == 0) {
        printf("MPI_Scatter | N=%d | Time=%f\n", N, end - start);
    }

    // free memory
    if (rank == 0) free(array);
    free(local_array);

    MPI_Finalize();    // finalize MPI
    return 0;
}
