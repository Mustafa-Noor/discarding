#include <mpi.h>
#include <stdio.h>

#define ARRAY_SIZE 10

int main(int argc, char *argv[]) {
    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        // Process 0: The Master
        int recv_buffer[ARRAY_SIZE];
        MPI_Status status;

        printf("Process 0 is ready to receive from ANY source...\n\n");

        // We still need to loop 'size - 1' times to get a message from every worker
        for (int i = 1; i < size; i++) {

            // KEY CHANGE: Using MPI_ANY_SOURCE and MPI_ANY_TAG
            MPI_Recv(recv_buffer, ARRAY_SIZE, MPI_INT,
                     MPI_ANY_SOURCE, MPI_ANY_TAG,
                     MPI_COMM_WORLD, &status);

            // After receiving, we check 'status' to see who actually sent it
            int actual_source = status.MPI_SOURCE;

            printf("Received from Rank %d: ", actual_source);
            for (int j = 0; j < ARRAY_SIZE; j++)
                printf("%d ", recv_buffer[j]);
            printf("\n");
        }

    } else {
        // Workers: Rank 1 to size-1
        int data[ARRAY_SIZE];
        for (int i = 0; i < ARRAY_SIZE; i++)
            data[i] = rank * 100 + i;

        // Workers send to rank 0
        MPI_Send(data, ARRAY_SIZE, MPI_INT, 0, rank, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
