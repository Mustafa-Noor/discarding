#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

#define N 1000 // total array size

int main(int argc, char** argv) {
    int rank, size;
    int *array = NULL;
    int *local_array;
    int *sendcounts; // number of elements to send to each process
    int *displs;     // displacements in the global array
    int local_n;
    int local_sum = 0, total_sum = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Allocate metadata buffers on all processes for the collective calls
    sendcounts = (int*) malloc(size * sizeof(int));
    displs = (int*) malloc(size * sizeof(int));

    // Compute sendcounts and displacements on root
    if (rank == 0) {
        array = (int*) malloc(N * sizeof(int));
        for (int i = 0; i < N; i++)
            array[i] = i + 1; // 1, 2, 3, ..., N

        int sum = 0;
        for (int i = 0; i < size; i++) {
            sendcounts[i] = N / size;
            if (i < N % size) sendcounts[i]++; // handle remainders
            displs[i] = sum;
            sum += sendcounts[i];
        }
    }

    // Broadcast distribution metadata so everyone knows their chunk size
    MPI_Bcast(sendcounts, size, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(displs, size, MPI_INT, 0, MPI_COMM_WORLD);
    local_n = sendcounts[rank];

    // Allocate local array based on the scattered local_n
    local_array = (int*) malloc(local_n * sizeof(int));

    // Scatter the actual data using variable displacements
    
    MPI_Scatterv(array, sendcounts, displs, MPI_INT, 
                 local_array, local_n, MPI_INT, 0, MPI_COMM_WORLD);

    // Compute local sum
    for (int i = 0; i < local_n; i++)
        local_sum += local_array[i];
    
    printf("Process %d: local sum = %d\n", rank, local_sum);

    // Reduce to get total sum on root
    MPI_Reduce(&local_sum, &total_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    // Use Gatherv to collect all local sums back to root (as requested in tasks)
    int *all_sums = NULL;
    int *gather_counts = NULL;
    int *gather_displs = NULL;

    if (rank == 0) {
        all_sums = (int*) malloc(size * sizeof(int));
        gather_counts = (int*) malloc(size * sizeof(int));
        gather_displs = (int*) malloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            gather_counts[i] = 1; // Each process sends 1 integer (its local sum)
            gather_displs[i] = i; 
        }
    }

    
    MPI_Gatherv(&local_sum, 1, MPI_INT, all_sums, gather_counts, gather_displs, MPI_INT, 0, MPI_COMM_WORLD);

    // Final output on root
    if (rank == 0) {
        printf("\n--- Final Results ---\n");
        printf("Total sum via Reduce = %d\n", total_sum);
        printf("Expected total sum   = %d\n", N * (N + 1) / 2);
        
        printf("Collected local sums: ");
        for (int i = 0; i < size; i++)
            printf("%d ", all_sums[i]);
        printf("\n");

        free(array);
        free(all_sums);
        free(gather_counts);
        free(gather_displs);
    }

    // Clean up
    free(sendcounts);
    free(displs);
    free(local_array);

    MPI_Finalize();
    return 0;
}
