#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

void naive_prefix_sum(int* local_arr, int local_n, int rank, int size) {
    int* global_arr = NULL;
    int N = local_n * size;

    // STEP 1: Gather all data to the root (Rank 0)
    if (rank == 0) {
        global_arr = (int*)malloc(N * sizeof(int));
    }

    // Root collects everything: O(N) communication
    MPI_Gather(local_arr, local_n, MPI_INT, global_arr, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // STEP 2: Sequential Computation on Root
    if (rank == 0) {
        // Root computes prefix sum for the entire N elements: O(N) computation
        for (int i = 1; i < N; i++) {
            global_arr[i] += global_arr[i - 1];
        }
    }

    // STEP 3: Scatter the results back to all processes
    // Root distributes segments back: O(N) communication
    MPI_Scatter(global_arr, local_n, MPI_INT, local_arr, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        free(global_arr);
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Set the problem size here
    int local_n = 12500; 
    int N = local_n * size; // Total N count
    int* data = (int*)malloc(local_n * sizeof(int));

    // Initialize data
    for (int i = 0; i < local_n; i++) data[i] = 1;

    // --- TIMING START ---
    MPI_Barrier(MPI_COMM_WORLD); // Ensure all processes start together
    double start = MPI_Wtime();

    naive_prefix_sum(data, local_n, rank, size);

    MPI_Barrier(MPI_COMM_WORLD); // Ensure all processes finish before stopping
    double end = MPI_Wtime();
    // --- TIMING END ---

    double local_elapsed = end - start;
    double max_elapsed;
    
    // Find the slowest process to get true parallel execution time
    MPI_Reduce(&local_elapsed, &max_elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("NAIVE APPROACH RESULTS\n");
        printf("Total N count: %d\n", N);
        printf("Processes (P): %d\n", size);
        printf("Execution Time: %f seconds\n", max_elapsed);
    }

    free(data);
    MPI_Finalize();
    return 0;
}
