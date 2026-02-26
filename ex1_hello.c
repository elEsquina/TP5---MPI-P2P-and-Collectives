#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    int mode = 2;
    if (argc > 1) mode = atoi(argv[1]);
    if (mode == 0) {
        printf("Hello World\n");
    } else if (mode == 1) {
        printf("Hello from rank %d of %d\n", rank, size);
    } else {
        if (rank == 0) printf("Hello World\n");
    }
    MPI_Finalize();
    return 0;
}
