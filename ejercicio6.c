#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int world_size, my_id;
    int n = 4;
    int *A = NULL, *x = NULL, *y = NULL;
    int *local_A = NULL, *local_x = NULL, *local_y = NULL;
    int block_rows;
    double t0, t1;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);

    if (n % world_size != 0) {
        if (my_id == 0) printf("Error: n no divisible\n");
        MPI_Finalize();
        return 0;
    }

    block_rows = n / world_size;

    if (my_id == 0) {
        A = malloc(n * n * sizeof(int));
        x = malloc(n * sizeof(int));
        y = calloc(n, sizeof(int));
        for (int i = 0; i < n; i++) {
            x[i] = i + 1;
            for (int j = 0; j < n; j++) {
                A[i*n + j] = (i+1) + (j+1);
            }
        }
    } else {
        x = malloc(n * sizeof(int));
        y = NULL;
    }

    local_A = malloc(block_rows * n * sizeof(int));
    local_x = malloc(n * sizeof(int));
    local_y = calloc(block_rows, sizeof(int));

    MPI_Bcast(x, n, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(A, block_rows*n, MPI_INT, local_A, block_rows*n, MPI_INT, 0, MPI_COMM_WORLD);

    MPI_Barrier(MPI_COMM_WORLD);
    t0 = MPI_Wtime();

    for (int i = 0; i < block_rows; i++) {
        for (int j = 0; j < n; j++) {
            local_y[i] += local_A[i*n + j] * x[j];
        }
    }

    if (my_id == 0) {
        for (int i = 0; i < block_rows; i++) y[i] = local_y[i];
        for (int src = 1; src < world_size; src++) {
            MPI_Recv(y + src*block_rows, block_rows, MPI_INT, src, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }
        t1 = MPI_Wtime();
        printf("y = [ ");
        for (int i = 0; i < n; i++) printf("%d ", y[i]);
        printf("]\nTiempo total: %.6f s\n", t1 - t0);
    } else {
        MPI_Send(local_y, block_rows, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    free(local_A);
    free(local_x);
    free(local_y);
    if (my_id == 0) {
        free(A);
        free(x);
        free(y);
    } else {
        free(x);
    }

    MPI_Finalize();
    return 0;
}
