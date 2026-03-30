#include <mpi.h>
#include <stdio.h>

#define ARRAY_SIZE 10

int main(int argc, char *argv[]) {

    int rank, size;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int data[ARRAY_SIZE];

    if (rank == 0) {

        for (int source = 1; source < size; source++) {

            int recv_buffer[ARRAY_SIZE];
            MPI_Status status;

            MPI_Recv(recv_buffer, ARRAY_SIZE, MPI_INT,
                     source, source,
                     MPI_COMM_WORLD, &status);

            printf("Process 0 received from %d: ",
                   source);

            for (int i = 0; i < ARRAY_SIZE; i++)
                printf("%d ", recv_buffer[i]);

            printf("\n");
        }

    } else {

        for (int i = 0; i < ARRAY_SIZE; i++)
            data[i] = rank * 100 + i;

        MPI_Send(data, ARRAY_SIZE, MPI_INT,
                 0, rank, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}
