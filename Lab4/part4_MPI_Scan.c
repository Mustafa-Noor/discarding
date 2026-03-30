#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    int value, prefix_sum;
    double start, end, local_elapsed, global_elapsed;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    value = rank + 1; // Each process has its rank+1 as its input value

    // Synchronize processes before timing
    MPI_Barrier(MPI_COMM_WORLD);
    start = MPI_Wtime();

    /* MPI_Scan parameters:
       1. &value: The send buffer (data contributed by this process)
       2. &prefix_sum: The receive buffer (result of the prefix operation)
       3. 1: Number of elements
       4. MPI_INT: Data type
       5. MPI_SUM: The operation to perform (prefix sum)
       6. MPI_COMM_WORLD: The communicator
    */
    MPI_Scan(&value, &prefix_sum, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

    end = MPI_Wtime();
    local_elapsed = end - start;

    // Reduce to find the maximum time across all processes for total execution time
    MPI_Reduce(&local_elapsed, &global_elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Total Execution Time (MPI_Scan): %f seconds\n", global_elapsed);
    }

    // Print result for each rank
    printf("Rank %d | Input: %d | Prefix Sum: %d\n", rank, value, prefix_sum);

    MPI_Finalize();
    return 0;
}
