#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

void parallel_prefix_sum(int* local_arr, int local_n, int rank, int size) {
    // STEP 1: Local Prefix Sum
    for (int i = 1; i < local_n; i++) {
        local_arr[i] += local_arr[i - 1];
    }

    // STEP 2: Compute Global Offsets
    int local_total = (local_n > 0) ? local_arr[local_n - 1] : 0;
    int offset = 0;

    MPI_Exscan(&local_total, &offset, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    if (rank == 0) offset = 0;

    // STEP 3: Apply Global Offset
    for (int i = 0; i < local_n; i++) {
        local_arr[i] += offset;
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Set N here
    int N = 100000; 
    int local_n = N / size;
    int* data = (int*)malloc(local_n * sizeof(int));

    for (int i = 0; i < local_n; i++) data[i] = 1;

    // --- TIMING START ---
    MPI_Barrier(MPI_COMM_WORLD); // Synchronize before starting the clock
    double start_time = MPI_Wtime();

    parallel_prefix_sum(data, local_n, rank, size);

    MPI_Barrier(MPI_COMM_WORLD); // Synchronize before stopping the clock
    double end_time = MPI_Wtime();
    // --- TIMING END ---

    double local_elapsed = end_time - start_time;
    double global_elapsed;

    // Find the maximum time taken across all processes
    MPI_Reduce(&local_elapsed, &global_elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Total N: %d | Processes: %d\n", N, size);
        printf("Parallel Prefix Sum Time: %f seconds\n", global_elapsed);
    }

    // Optional: Print small verification for N=8
    if (N <= 8) {
        for (int i = 0; i < local_n; i++) {
            printf("Rank %d | Index %d | Sum: %d\n", rank, i, data[i]);
        }
    }

    free(data);
    MPI_Finalize();
    return 0;
}
