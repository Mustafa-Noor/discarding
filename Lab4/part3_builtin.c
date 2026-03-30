#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char** argv) {

    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int sendbuf = rank + 1;                      // each process data
    int *recvbuf = (int*) malloc(size * sizeof(int));

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();

    // built-in allgather
    MPI_Allgather(&sendbuf, 1, MPI_INT,
                  recvbuf, 1, MPI_INT,
                  MPI_COMM_WORLD);

    double end = MPI_Wtime();

    printf("Rank %d: ", rank);
    for (int i = 0; i < size; i++)
        printf("%d ", recvbuf[i]);
    printf("\n");

    if (rank == 0) {
        printf("Time: %f\n", end - start);
    }

    free(recvbuf);
    MPI_Finalize();
    return 0;
}
