#include <stdio.h>      // for printf
#include <stdlib.h>     // for malloc
#include <string.h>     // for memcpy
#include <mpi.h>        // MPI library

int main(int argc, char** argv) {

    int rank, size;

    MPI_Init(&argc, &argv);                      // initialize MPI
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);        // get rank
    MPI_Comm_size(MPI_COMM_WORLD, &size);        // get number of processes

    int sendcount = 1;                           // each process sends 1 integer
    int recvcount = 1;                           // same amount received per step

    int sendbuf = rank + 1;                      // example data (1,2,3,...)
    int *recvbuf = (int*) malloc(size * sizeof(int)); // buffer to store all data

    // place own data in correct position
    recvbuf[rank] = sendbuf;

    int left  = (rank - 1 + size) % size;        // previous process (circular)
    int right = (rank + 1) % size;               // next process (circular)

    int temp = sendbuf;                          // temp buffer for sending

    MPI_Barrier(MPI_COMM_WORLD);                 // sync before timing
    double start = MPI_Wtime();                  // start time

    // ring communication: repeat size-1 times
    for (int step = 1; step < size; step++) {

        // send current data to right neighbor
        MPI_Send(&temp, sendcount, MPI_INT,
                 right, 0, MPI_COMM_WORLD);

        // receive new data from left neighbor
        MPI_Recv(&temp, recvcount, MPI_INT,
                 left, 0, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);

        // store received data in correct position
        int index = (rank - step + size) % size;
        recvbuf[index] = temp;
    }

    double end = MPI_Wtime();                    // end time

    // print result at each process
    printf("Rank %d: ", rank);
    for (int i = 0; i < size; i++)
        printf("%d ", recvbuf[i]);
    printf("\n");

    if (rank == 0) {
        printf("Time: %f\n", end - start);
    }

    free(recvbuf);                               // free memory
    MPI_Finalize();                              // finalize MPI
    return 0;
}
