#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    int rank, size;
    int value, my_sum, received_val;
    double start, end, local_elapsed, global_elapsed;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    value = rank + 1;
    my_sum = value;        // Track sum of current subtree range
    int prefix_sum = value; // Accumulate personal prefix result

    // Synchronize and start timer
    MPI_Barrier(MPI_COMM_WORLD);
    start = MPI_Wtime();

    // Logarithmic Loop: O(log P)
    for (int d = 1; d < size; d *= 2) {
        int partner = rank ^ d; // Identify neighbor at distance d

        // Swap partial sums with the partner
        MPI_Sendrecv(&my_sum, 1, MPI_INT, partner, 0,
                     &received_val, 1, MPI_INT, partner, 0,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        // If partner is to my left, their sum contributes to my prefix
        if (partner < rank) {
            prefix_sum += received_val;
        }

        // Both update their total 'range sum' for the next tree level
        my_sum += received_val;
    }

    end = MPI_Wtime();
    local_elapsed = end - start;

    // Get the max time taken by any process (Total Execution Time)
    MPI_Reduce(&local_elapsed, &global_elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Total Parallel Execution Time: %f seconds\n", global_elapsed);
    }

    // Individual results (for verification)
    printf("Rank %d: prefix sum = %d\n", rank, prefix_sum);

    MPI_Finalize();
    return 0;
}
