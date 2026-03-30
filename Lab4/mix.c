#include <mpi.h>      // MPI library
#include <stdio.h>    // Standard I/O

int main(int argc, char** argv) {

    int rank, size;   // rank = process ID, size = total processes
    int a = 0, b = 0; // a = value to share, b = result value

    // Initialize MPI environment
    MPI_Init(&argc, &argv);

    // Get process ID
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Get total number of processes
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Only process 0 initializes value of 'a'
    if (rank == 0)
        a = 5;

    // Broadcast 'a' from process 0 to all processes
    // After this, every process has the same value of 'a'
    MPI_Bcast(&a, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // -------- Point-to-Point Communication --------

    if (rank == 0) {

        // Process 0 sends value of 'a' to process 1
        MPI_Send(&a, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);

        // Process 0 receives computed value into 'b' from process 1
        MPI_Recv(&b, 1, MPI_INT, 1, 1, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);

    } else if (rank == 1) {

        // Process 1 receives value into 'b' from process 0
        MPI_Recv(&b, 1, MPI_INT, 0, 0, MPI_COMM_WORLD,
                 MPI_STATUS_IGNORE);

        // Process 1 adds local 'a' to received value
        b += a;

        // Process 1 sends updated result back to process 0
        MPI_Send(&b, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
    }

    // Each process prints its result
    printf("Rank %d: b = %d\n", rank, b);

    // Finalize MPI environment
    MPI_Finalize();

    return 0;
}
