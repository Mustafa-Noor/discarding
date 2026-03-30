#include <mpi.h>      // MPI library for parallel communication
#include <stdio.h>    // Standard input/output library

int main(int argc, char** argv) {

int rank, size;      // rank = ID of process, size = total number of processes

int a = 1, b = 2, c = 3;   // initial values for variables

MPI_Status status;   // used to store information about received message

MPI_Init(&argc, &argv);   // initialize MPI environment

MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // get rank (ID) of current process

MPI_Comm_size(MPI_COMM_WORLD, &size);   // get total number of processes

// check if program is running with exactly 2 processes
if (size != 2) {

if (rank == 0) printf("Run with 2 processes.\n"); // only process 0 prints message

MPI_Finalize();   // cleanly exit MPI environment

return 0;         // terminate program

}

// behavior of process 0
if (rank == 0) {

MPI_Send(&a, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
// process 0 sends value of a (1) to process 1
// count = 1 element
// datatype = MPI_INT
// destination = process 1
// tag = 0

MPI_Recv(&b, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, &status);
// process 0 receives an integer from process 1
// message must come from rank 1 with tag 1
// received value will be stored in variable b

printf("P0: b = %d\n", b);   // print value received into b

}

// behavior of process 1
else {

MPI_Recv(&c, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, &status);
// process 1 receives value sent by process 0
// expects message from rank 0 with tag 0
// received value is stored in variable c

MPI_Send(&c, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
// process 1 sends the value of c back to process 0
// destination = rank 0
// tag = 1

printf("P1: c = %d\n", c);   // print value of c

}

MPI_Finalize();   // finalize MPI environment

return 0;         // end program
}
