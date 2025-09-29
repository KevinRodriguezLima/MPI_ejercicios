#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char** argv) {
    int n = 4;
    int world_size, my_id;
    int *A = NULL, *x = NULL, *y = NULL;
    int *local_A = NULL, *local_y = NULL;
    int cols;

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_id);

    if (n % world_size != 0) {
        if (my_id == 0) printf("n no es divisible entre procesos\n");
        MPI_Finalize();
        return 0;
    }

    cols = n / world_size;
    local_A = malloc(n * cols * sizeof(int));
    local_y = calloc(n, sizeof(int));

    if (my_id == 0) {
        A = malloc(n * n * sizeof(int));
        x = malloc(n * sizeof(int));
        y = malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
            x[i] = i + 1;
            for (int j = 0; j < n; j++) {
                A[i*n + j] = (i + 1) * (j + 1);
            }
        }
    } else {
        x = malloc(n * sizeof(int));
    }

    MPI_Bcast(x, n, MPI_INT, 0, MPI_COMM_WORLD);

    if (my_id == 0) {
        for (int p = 0; p < world_size; p++) {
            if (p == 0) {
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < cols; j++)
                        local_A[i*cols + j] = A[i*n + j];
            } else {
                int *buffer = malloc(n * cols * sizeof(int));
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < cols; j++)
                        buffer[i*cols + j] = A[i*n + p*cols + j];
                MPI_Send(buffer, n*cols, MPI_INT, p, 0, MPI_COMM_WORLD);
                free(buffer);
            }
        }
    } else {
        MPI_Recv(local_A, n*cols, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    double t0 = MPI_Wtime();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < cols; j++) {
            local_y[i] += local_A[i*cols + j] * x[my_id*cols + j];
        }
    }

    if (my_id == 0) y = malloc(n * sizeof(int));
    MPI_Reduce(local_y, y, n, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    double t1 = MPI_Wtime();

    if (my_id == 0) {
        printf("Vector resultado: ");
        for (int i = 0; i < n; i++) printf("%d ", y[i]);
        printf("\nTiempo total: %.6f s\n", t1 - t0);
        free(A);
        free(x);
        free(y);
    } else {
        free(x);
    }

    free(local_A);
    free(local_y);

    MPI_Finalize();
    return 0;
}
