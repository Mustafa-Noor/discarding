#include <mpi.h>     // MPI library for parallel communication
#include <stdio.h>   // Standard input/output library

int main(int argc, char** argv) {

int rank, size;     // rank = process ID, size = number of processes
int data;           // variable to broadcast

MPI_Init(&argc, &argv);   // initialize MPI environment

MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // get process rank
MPI_Comm_size(MPI_COMM_WORLD, &size);   // get total number of processes

// only process 0 initializes the data
if (rank == 0) 
    data = 99;

// broadcast value of data from root (process 0) to all processes
MPI_Bcast(&data, 1, MPI_INT, 0, MPI_COMM_WORLD);

// after the first broadcast, process 1 changes the value
if (rank == 1) 
    data = 100; 

// second broadcast, but now process 1 is the root
MPI_Bcast(&data, 1, MPI_INT, 1, MPI_COMM_WORLD);

// print final value on each process
printf("Rank %d: data = %d\n", rank, data);

MPI_Finalize();   // finalize MPI

return 0;
}
