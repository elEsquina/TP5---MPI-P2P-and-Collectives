#include <stdio.h>
#include <mpi.h>

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    int value = 0;
    while (1) {
        if (rank == 0) {
            if (scanf("%d", &value) != 1) value = -1;
        }
        MPI_Bcast(&value, 1, MPI_INT, 0, MPI_COMM_WORLD);
        if (value < 0) break;
        printf("Process %d got %d\n", rank, value);
    }
    MPI_Finalize();
    return 0;
}
