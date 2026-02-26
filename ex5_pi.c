#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char **argv) {
    MPI_Init(&argc, &argv);
    int rank, nprocs;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    long long n = 100000000;
    if (argc > 1) n = atoll(argv[1]);
    if (n <= 0) {
        if (rank == 0) printf("N must be positive\n");
        MPI_Finalize();
        return 1;
    }
    long long base = n / nprocs;
    long long rem = n % nprocs;
    long long start_i = rank * base + (rank < rem ? rank : rem);
    long long local_n = base + (rank < rem ? 1 : 0);
    double step = 1.0 / (double)n;
    double local_sum = 0.0;
    double t0 = MPI_Wtime();
    for (long long i = 0; i < local_n; ++i) {
        long long idx = start_i + i;
        double x = (idx + 0.5) * step;
        local_sum += 4.0 / (1.0 + x * x);
    }
    double global_sum = 0.0;
    MPI_Reduce(&local_sum, &global_sum, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    double t1 = MPI_Wtime();
    if (rank == 0) {
        double pi = step * global_sum;
        printf("pi=%.12f time=%f\n", pi, t1 - t0);
    }
    MPI_Finalize();
    return 0;
}
