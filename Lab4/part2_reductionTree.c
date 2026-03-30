#include <stdio.h>      // for printf
#include <mpi.h>        // MPI library

int main(int argc, char** argv) {

    int rank, size;
    int value = 1;      // each process contributes value = 1
    int temp;           // temporary variable for receiving
    int step;           // step size in tree

    MPI_Init(&argc, &argv);                      // initialize MPI
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);        // get rank
    MPI_Comm_size(MPI_COMM_WORLD, &size);        // get total processes

    MPI_Barrier(MPI_COMM_WORLD);                 // sync before timing
    double start = MPI_Wtime();                  // start time

    // binary tree reduction
    for (step = 1; step < size; step *= 2) {

        // if rank is receiver in this step
        if (rank % (2 * step) == 0) {

            // check if sender exists
            if (rank + step < size) {

                // receive value from partner
                MPI_Recv(&temp, 1, MPI_INT,
                         rank + step, 0,
                         MPI_COMM_WORLD, MPI_STATUS_IGNORE);

                // add received value
                value += temp;
            }

        } else {

            // send to parent and exit loop
            MPI_Send(&value, 1, MPI_INT,
                     rank - step, 0, MPI_COMM_WORLD);
            break;  // important: stop participating after sending
        }
    }

    double end = MPI_Wtime();                    // end time

    // root prints final result and time
    if (rank == 0) {
        printf("Tree Reduce | P=%d | Sum=%d | Time=%f\n",
               size, value, end - start);
    }

    MPI_Finalize();                             // finalize MPI
    return 0;
}
