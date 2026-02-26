#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

void matrixVectorMult(double *A, double *b, double *x, int size) {
    for (int i = 0; i < size; ++i) {
        double sum = 0.0;
        for (int j = 0; j < size; ++j) sum += A[i * size + j] * b[j];
        x[i] = sum;
    }
}

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    int rank, nprocs;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    if (argc != 2) {
        if (rank == 0) printf("Usage: %s <matrix_size>\n", argv[0]);
        MPI_Finalize();
        return 1;
    }
    int size = atoi(argv[1]);
    if (size <= 0) {
        if (rank == 0) printf("Matrix size must be positive.\n");
        MPI_Finalize();
        return 1;
    }
    int *counts = NULL;
    int *displs = NULL;
    int *counts_x = NULL;
    int *displs_x = NULL;
    double *A = NULL;
    double *b = (double *)malloc((size_t)size * sizeof(double));
    double *x_serial = NULL;
    double *x_parallel = NULL;
    if (rank == 0) {
        A = (double *)malloc((size_t)size * size * sizeof(double));
        x_serial = (double *)malloc((size_t)size * sizeof(double));
        x_parallel = (double *)malloc((size_t)size * sizeof(double));
        if (!A || !x_serial || !x_parallel || !b) {
            MPI_Finalize();
            return 1;
        }
        srand48(42);
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) A[i * size + j] = drand48();
        }
        for (int i = 0; i < size; ++i) b[i] = drand48();
        matrixVectorMult(A, b, x_serial, size);
    }
    MPI_Bcast(b, size, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    counts = (int *)malloc((size_t)nprocs * sizeof(int));
    displs = (int *)malloc((size_t)nprocs * sizeof(int));
    counts_x = (int *)malloc((size_t)nprocs * sizeof(int));
    displs_x = (int *)malloc((size_t)nprocs * sizeof(int));
    if (!counts || !displs || !counts_x || !displs_x) {
        MPI_Finalize();
        return 1;
    }
    int base = size / nprocs;
    int rem = size % nprocs;
    int offset = 0;
    int offset_x = 0;
    for (int p = 0; p < nprocs; ++p) {
        int rows = base + (p < rem ? 1 : 0);
        counts[p] = rows * size;
        displs[p] = offset;
        offset += rows * size;
        counts_x[p] = rows;
        displs_x[p] = offset_x;
        offset_x += rows;
    }
    int local_rows = counts_x[rank];
    double *local_A = (double *)malloc((size_t)local_rows * size * sizeof(double));
    double *local_x = (double *)malloc((size_t)local_rows * sizeof(double));
    if (!local_A || !local_x) {
        MPI_Finalize();
        return 1;
    }
    double t0 = MPI_Wtime();
    MPI_Scatterv(A, counts, displs, MPI_DOUBLE, local_A, local_rows * size, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    for (int i = 0; i < local_rows; ++i) {
        double sum = 0.0;
        for (int j = 0; j < size; ++j) sum += local_A[i * size + j] * b[j];
        local_x[i] = sum;
    }
    MPI_Gatherv(local_x, local_rows, MPI_DOUBLE, x_parallel, counts_x, displs_x, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    double t1 = MPI_Wtime();
    if (rank == 0) {
        double max_error = 0.0;
        for (int i = 0; i < size; ++i) {
            double diff = fabs(x_parallel[i] - x_serial[i]);
            if (diff > max_error) max_error = diff;
        }
        printf("Time = %f s\n", t1 - t0);
        printf("Max error = %e\n", max_error);
    }
    free(local_A);
    free(local_x);
    free(counts);
    free(displs);
    free(counts_x);
    free(displs_x);
    if (rank == 0) {
        free(A);
        free(b);
        free(x_serial);
        free(x_parallel);
    } else {
        free(b);
    }
    MPI_Finalize();
    return 0;
}
